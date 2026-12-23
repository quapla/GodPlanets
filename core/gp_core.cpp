// GodPlanet - class GodPlanetCore for Godot: runs one translated program in a thread of its own.
// (C) 2026 GodPlanet project. MPL 2.0.
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/godot.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>
#include "gp_screen.h"
#include "gp_os.h"
#include <thread>
#include <atomic>
#undef W
#undef H
namespace GodPlanet { namespace vpa { void reset_all(); void run_all(); void fini_all(); } }
using namespace godot; namespace G = GodPlanet;
static std::atomic<bool> g_run; static std::thread g_th; static std::atomic<int> g_code;
class GodPlanetCore : public RefCounted {
  GDCLASS(GodPlanetCore, RefCounted)
  int scale = 1; PackedByteArray last; uint32_t seen = 0;
protected:
  static void _bind_methods() {
    ClassDB::bind_method(D_METHOD("start", "program", "args", "cwd", "exe_dir"), &GodPlanetCore::start); ClassDB::bind_method(D_METHOD("is_running"), &GodPlanetCore::is_running); ClassDB::bind_method(D_METHOD("exit_code"), &GodPlanetCore::exit_code); ClassDB::bind_method(D_METHOD("stop"), &GodPlanetCore::stop);
    ClassDB::bind_method(D_METHOD("take_output"), &GodPlanetCore::take_output); ClassDB::bind_method(D_METHOD("in_graphics"), &GodPlanetCore::in_graphics); ClassDB::bind_method(D_METHOD("frame_serial"), &GodPlanetCore::frame_serial); ClassDB::bind_method(D_METHOD("frame_size"), &GodPlanetCore::frame_size); ClassDB::bind_method(D_METHOD("frame_rgba"), &GodPlanetCore::frame_rgba);
    ClassDB::bind_method(D_METHOD("set_scale", "s"), &GodPlanetCore::set_scale); ClassDB::bind_method(D_METHOD("push_key", "bios_code"), &GodPlanetCore::push_key); ClassDB::bind_method(D_METHOD("push_vk", "vk", "down"), &GodPlanetCore::push_vk); ClassDB::bind_method(D_METHOD("set_mods", "mask"), &GodPlanetCore::set_mods); ClassDB::bind_method(D_METHOD("push_mouse", "x", "y", "buttons"), &GodPlanetCore::push_mouse); ClassDB::bind_method(D_METHOD("push_wheel", "dir"), &GodPlanetCore::push_wheel);
    ClassDB::bind_method(D_METHOD("take_mouse_warp"), &GodPlanetCore::take_mouse_warp); ClassDB::bind_method(D_METHOD("sound_hz"), &GodPlanetCore::sound_hz); }
public:
  bool start(const String& program, const PackedStringArray& args, const String& cwd, const String& exe_dir) {
    if (g_run) return false; if (g_th.joinable()) g_th.join();
    if (program != "vpa") return false;
    static std::string a[256]; int n = 0; for (int i = 0; i < args.size() && n < 256; i++) a[n++] = args[i].utf8().get_data();
    G::rt::cwd = cwd.utf8().get_data(); G::rt::exedir = exe_dir.utf8().get_data(); for (auto* s : {&G::rt::cwd, &G::rt::exedir}) { for (auto& c : *s) if (c == '\\') c = '/'; while (s->size() > 1 && s->back() == '/') s->pop_back(); } G::rt::exename = "VPA64.EXE";
    G::scr::setscale(scale); G::host::begin(); G::rt::outhook = G::host::out; G::rt::inhook = G::host::inkey; G::rt::sleephook = G::host::sleep; g_run = true; g_code = 0;
    g_th = std::thread([n] { g_code = G::rt::runprog(G::vpa::reset_all, G::vpa::run_all, G::vpa::fini_all, a, n); G::scr::gopen = false; g_run = false; }); return true; }
  bool is_running() const { return g_run; } int exit_code() const { return g_code; } void stop() { G::host::stop(); }
  PackedByteArray take_output() { std::string s = G::host::take(); PackedByteArray b; b.resize(s.size()); if (s.size()) memcpy(b.ptrw(), s.data(), s.size()); return b; }
  bool in_graphics() const { return G::scr::gopen; }
  int64_t frame_serial() { std::unique_lock<std::recursive_mutex> l(G::scr::mx, std::try_to_lock); if (l.owns_lock() && G::scr::lockdepth <= 0 && G::scr::serial != seen && G::scr::gopen) { seen = G::scr::serial; size_t n = G::scr::hi.size(); last.resize(n * 4); uint32_t p[16]; for (int i = 0; i < 16; i++) { uint32_t c = G::scr::pal(i); p[i] = 0xFF000000u | (c & 255) << 16 | (c & 0xFF00) | (c >> 16 & 255); } uint32_t* d = (uint32_t*)last.ptrw(); const uint8_t* s = G::scr::hi.data(); for (size_t i = 0; i < n; i++) d[i] = p[s[i] & 15]; } return seen; }
  Vector2i frame_size() const { return Vector2i(G::scr::W, G::scr::H); } PackedByteArray frame_rgba() const { return last; }
  void set_scale(int s) { scale = s < 1 ? 1 : s > 4 ? 4 : s; } void push_key(int k) { G::host::key(k); } void push_vk(int k, bool d) { G::host::vkey(k, d); } void set_mods(int m) { G::host::mods(m); } void push_mouse(int x, int y, int b) { G::host::mouse(x, y, b); } void push_wheel(int d) { G::host::wheel(d); }
  Vector2i take_mouse_warp() { int x, y; return G::host::warp(x, y) ? Vector2i(x, y) : Vector2i(-1, -1); } int sound_hz() const { return G::host::tone(); } };
static void gp_init(ModuleInitializationLevel l) { if (l == MODULE_INITIALIZATION_LEVEL_SCENE) ClassDB::register_class<GodPlanetCore>(); }
static void gp_term(ModuleInitializationLevel l) { if (l == MODULE_INITIALIZATION_LEVEL_SCENE) { if (g_run) { G::host::stop(); for (int i = 0; i < 300 && g_run; i++) std::this_thread::sleep_for(std::chrono::milliseconds(10)); } if (g_th.joinable()) { if (g_run) g_th.detach(); else g_th.join(); } } }
extern "C" GDExtensionBool GDE_EXPORT godplanet_init(GDExtensionInterfaceGetProcAddress a, GDExtensionClassLibraryPtr b, GDExtensionInitialization* c) { GDExtensionBinding::InitObject o(a, b, c); o.register_initializer(gp_init); o.register_terminator(gp_term); o.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE); return o.init(); }
