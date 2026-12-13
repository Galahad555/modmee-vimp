// ------------------------------------------------------------------------------------------------
// vimp_ext.inc - an interface for other mods, added in the vimp fork of Modmee (GPL-3.0-or-later, as
// the rest of Modmee). vimp is a LAN multiplayer plugin for VISE: each player's copy on the other
// players' screens is a ped of its own model. Through this interface vimp
//   - reads the played character's body (size, skin tone, body sliders) as a short text, and
//   - asks Modmee to put such a body on every person of a model (the copies), the same way a saved
//     "person of the world" edit (NpcEdit, creator.inc) goes on everyone of a model - but only in
//     memory, never written to modmee_npc_*.txt, and only while vimp keeps asking (a lease).
//
// Text format, one item per line (the lines of Modmee's own files):
//   size <f>        the body's size, 0 = as the game made it
//   skin <i>        skin tone -100 .. 100
//   ctl <hex> <f>   a body control and its value
//
// Calls may come from any thread; the work is done on Modmee's tick (the script thread).
// ------------------------------------------------------------------------------------------------
namespace vx {

constexpr double LEASE_S = 15.0;     // a body vimp stopped asking for comes off after this long

struct Want {
    std::string text;
    std::chrono::steady_clock::time_point until{};
};

std::mutex g_mu;
std::string g_player_text;                           // the played body, refreshed on the tick
std::unordered_map<uint64_t, Want> g_wants;          // model -> body vimp asks for
std::unordered_map<uint64_t, std::string> g_put;     // model -> text of the edit we put in g_npc_edits
double g_snap_at = -1.0;

std::string player_text()
{
    std::string s;
    char b[64];
    snprintf(b, sizeof b, "size %.4f\n", g_cc_size);
    s += b;
    if (g_cc_skin) {
        snprintf(b, sizeof b, "skin %d\n", g_cc_skin);
        s += b;
    }
    std::vector<std::pair<uint32_t, float>> ctl(g_cc_over.begin(), g_cc_over.end());
    std::sort(ctl.begin(), ctl.end());
    for (const auto& [id, v] : ctl) {
        snprintf(b, sizeof b, "ctl %08x %.4f\n", id, v);
        s += b;
    }
    return s;
}

bool parse(const std::string& text, uint64_t model, NpcEdit& e)
{
    e = NpcEdit{};
    e.model = model;
    size_t at = 0;
    while (at < text.size()) {
        size_t end = text.find('\n', at);
        if (end == std::string::npos)
            end = text.size();
        const std::string line = text.substr(at, end - at);
        at = end + 1;
        unsigned id = 0;
        float v = 0;
        int sv = 0;
        if (sscanf(line.c_str(), "size %f", &v) == 1 && std::isfinite(v))
            e.size = v > 0 ? std::clamp(v, CC_MIN_SIZE, CC_MAX_SIZE) : 0;
        else if (sscanf(line.c_str(), "skin %d", &sv) == 1)
            e.skin = std::clamp(sv, -100, 100);
        else if (sscanf(line.c_str(), "ctl %x %f", &id, &v) == 2 && std::isfinite(v) && e.ctl.size() < 2000)
            e.ctl.emplace_back(id, std::clamp(v, CC_MIN_CTL, CC_MAX_CTL));
    }
    std::sort(e.ctl.begin(), e.ctl.end());
    return e.size > 0 || e.skin != 0 || !e.ctl.empty();
}

NpcEdit* find_edit(uint64_t model)
{
    for (NpcEdit& x : g_npc_edits)
        if (x.model == model)
            return &x;
    return nullptr;
}

void take_off(uint64_t model)
{
    const auto it = g_put.find(model);
    if (it == g_put.end())
        return;
    g_put.erase(it);
    const size_t before = g_npc_edits.size();
    g_npc_edits.erase(std::remove_if(g_npc_edits.begin(), g_npc_edits.end(), [&](const NpcEdit& x) { return x.model == model; }),
                      g_npc_edits.end());
    if (g_npc_edits.size() != before) {
        ++g_npc_gen;
        logf("vimp: body of model %016llx taken off (no longer asked for)", static_cast<unsigned long long>(model));
    }
}

// On Modmee's tick.
void tick()
{
    if (g_now - g_snap_at >= 0.5 || g_snap_at < 0) {
        g_snap_at = g_now;
        std::string t = player_text();
        std::lock_guard<std::mutex> lk(g_mu);
        g_player_text.swap(t);
    }
    std::unordered_map<uint64_t, Want> wants;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        const auto now = std::chrono::steady_clock::now();
        for (auto it = g_wants.begin(); it != g_wants.end();)
            it = it->second.until < now ? g_wants.erase(it) : std::next(it);
        wants = g_wants;
    }
    // Bodies no longer asked for come off.
    std::vector<uint64_t> gone;
    for (const auto& [model, text] : g_put)
        if (!wants.count(model))
            gone.push_back(model);
    for (uint64_t m : gone)
        take_off(m);
    for (const auto& [model, want] : wants) {
        if (!g_npc_loaded)
            break;  // the saved people of the world first: npc_load_all() starts the list anew
        if (model_child(model))
            continue;
        NpcEdit* have = find_edit(model);
        const auto put = g_put.find(model);
        if (have && put == g_put.end())
            continue;  // the player's own saved edit of this model: theirs wins
        if (have && put != g_put.end() && put->second == want.text)
            continue;  // already on
        NpcEdit e;
        if (!parse(want.text, model, e)) {
            take_off(model);
            continue;
        }
        if (have)
            g_npc_edits.erase(std::remove_if(g_npc_edits.begin(), g_npc_edits.end(), [&](const NpcEdit& x) { return x.model == model; }),
                              g_npc_edits.end());
        e.gen = ++g_npc_gen;
        g_npc_edits.push_back(e);
        g_put[model] = want.text;
        logf("vimp: body for model %016llx - size %.3f, skin tone %d %%, %zu body controls", static_cast<unsigned long long>(model), e.size, e.skin,
             e.ctl.size());
    }
}

void shutdown()
{
    std::vector<uint64_t> all;
    for (const auto& [model, text] : g_put)
        all.push_back(model);
    for (uint64_t m : all)
        take_off(m);
    std::lock_guard<std::mutex> lk(g_mu);
    g_wants.clear();
}

}  // namespace vx
