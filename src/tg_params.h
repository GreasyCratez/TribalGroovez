// Written by tools/panel.py: do not edit. The order and the ids are permanent.
#pragma once
#include "mpc_plugin.h"
namespace tg {
enum Param {
    p_volume, p_pattern, p_tempo, p_swing, p_scale, p_trans, p_ddep, p_dtime, p_dsync, p_dmot, p_fxtype, p_edit1,
    p_edit2, p_fxmot, p_acc, p_acclen, p_sacc, p_sacclen, p_rtype, p_dial, p_mode, p_row, p_play, p_rec,
    p_stop, p_tap, p_roll, p_up, p_down, p_write, p_patset, p_keyb, p_shift, p_left, p_right, p_metro,
    p_start, p_protect, p_follow, p_notes, p_chan, p_velo, p_knobs, p_base, p_view, p_bank, p_octave, p_song,
    p_songpos, p_sview, p_slane, p_sf1, p_sf2, p_sf3, p_sf4, p_sf5, p_sf6, p_sf7, p_sf8, p_sf9,
    p_sf10, p_sf11, p_sf12, p_sf13, p_sf14, p_sf15, p_sf16, p_sk1, p_sk2, p_sk3, p_sk4, p_sk5,
    p_sk6, p_sk7, p_sk8, p_sk9, p_sk10, p_sk11, p_sk12, p_sk13, p_sk14, p_sk15, p_sk16, p_part,
    p_solo, p_mutek, p_e_pitch, p_e_egt, p_e_level, p_e_pan, p_e_aeg, p_e_fx, p_e_cut, p_e_res, p_e_egi, p_e_drv,
    p_e_wave, p_e_len, p_e_mute, p_lane, p_kw, p_km, p_kfx, p_ka, p_prev, p_next, p_st1, p_st2,
    p_st3, p_st4, p_st5, p_st6, p_st7, p_st8, p_st9, p_st10, p_st11, p_st12, p_st13, p_st14,
    p_st15, p_st16, p_f1, p_f2, p_f3, p_f4, p_f5, p_f6, p_f7, p_f8, p_f9, p_f10,
    p_f11, p_f12, p_f13, p_f14, p_f15, p_f16, p_pk1, p_pk2, p_pk3, p_pk4, p_pk5, p_pk6,
    p_pk7, p_pk8, p_pk9, p_pk10, p_pk11, p_pk12, p_pk13, p_pk14, p_pk15, p_pk16, p_p1_pitch, p_p1_egt,
    p_p1_level, p_p1_pan, p_p1_aeg, p_p1_fx, p_p1_wave, p_p1_mot, p_p1_len, p_p1_roll, p_p1_mute, p_p2_pitch, p_p2_egt, p_p2_level,
    p_p2_pan, p_p2_aeg, p_p2_fx, p_p2_wave, p_p2_mot, p_p2_len, p_p2_roll, p_p2_mute, p_p3_pitch, p_p3_egt, p_p3_level, p_p3_pan,
    p_p3_aeg, p_p3_fx, p_p3_wave, p_p3_mot, p_p3_len, p_p3_roll, p_p3_mute, p_p4_pitch, p_p4_egt, p_p4_level, p_p4_pan, p_p4_aeg,
    p_p4_fx, p_p4_wave, p_p4_mot, p_p4_len, p_p4_roll, p_p4_mute, p_p5a_pitch, p_p5a_egt, p_p5a_level, p_p5a_pan, p_p5a_aeg, p_p5a_fx,
    p_p5a_wave, p_p5a_mot, p_p5a_len, p_p5a_roll, p_p5a_mute, p_p5b_pitch, p_p5b_egt, p_p5b_level, p_p5b_pan, p_p5b_aeg, p_p5b_fx, p_p5b_wave,
    p_p5b_mot, p_p5b_len, p_p5b_roll, p_p5b_mute, p_p6a_pitch, p_p6a_egt, p_p6a_level, p_p6a_pan, p_p6a_aeg, p_p6a_fx, p_p6a_wave, p_p6a_mot,
    p_p6a_len, p_p6a_roll, p_p6a_mute, p_p6b_pitch, p_p6b_egt, p_p6b_level, p_p6b_pan, p_p6b_aeg, p_p6b_fx, p_p6b_wave, p_p6b_mot, p_p6b_len,
    p_p6b_roll, p_p6b_mute, p_s1_pitch, p_s1_egt, p_s1_level, p_s1_pan, p_s1_aeg, p_s1_fx, p_s1_wave, p_s1_mot, p_s1_len, p_s1_roll,
    p_s1_mute, p_s2_pitch, p_s2_egt, p_s2_level, p_s2_pan, p_s2_aeg, p_s2_fx, p_s2_wave, p_s2_mot, p_s2_len, p_s2_roll, p_s2_mute,
    p_s1_cut, p_s1_res, p_s1_egi, p_s1_drv, p_s2_cut, p_s2_res, p_s2_egi, p_s2_drv, p_ac_mute, p_sa_mute, p_g1_1, p_g1_2,
    p_g1_3, p_g1_4, p_g1_5, p_g1_6, p_g1_7, p_g1_8, p_g1_9, p_g1_10, p_g1_11, p_g1_12, p_g1_13, p_g1_14,
    p_g1_15, p_g1_16, p_g2_1, p_g2_2, p_g2_3, p_g2_4, p_g2_5, p_g2_6, p_g2_7, p_g2_8, p_g2_9, p_g2_10,
    p_g2_11, p_g2_12, p_g2_13, p_g2_14, p_g2_15, p_g2_16, p_g3_1, p_g3_2, p_g3_3, p_g3_4, p_g3_5, p_g3_6,
    p_g3_7, p_g3_8, p_g3_9, p_g3_10, p_g3_11, p_g3_12, p_g3_13, p_g3_14, p_g3_15, p_g3_16, p_g4_1, p_g4_2,
    p_g4_3, p_g4_4, p_g4_5, p_g4_6, p_g4_7, p_g4_8, p_g4_9, p_g4_10, p_g4_11, p_g4_12, p_g4_13, p_g4_14,
    p_g4_15, p_g4_16, p_g5_1, p_g5_2, p_g5_3, p_g5_4, p_g5_5, p_g5_6, p_g5_7, p_g5_8, p_g5_9, p_g5_10,
    p_g5_11, p_g5_12, p_g5_13, p_g5_14, p_g5_15, p_g5_16, p_g6_1, p_g6_2, p_g6_3, p_g6_4, p_g6_5, p_g6_6,
    p_g6_7, p_g6_8, p_g6_9, p_g6_10, p_g6_11, p_g6_12, p_g6_13, p_g6_14, p_g6_15, p_g6_16, p_g7_1, p_g7_2,
    p_g7_3, p_g7_4, p_g7_5, p_g7_6, p_g7_7, p_g7_8, p_g7_9, p_g7_10, p_g7_11, p_g7_12, p_g7_13, p_g7_14,
    p_g7_15, p_g7_16, p_g8_1, p_g8_2, p_g8_3, p_g8_4, p_g8_5, p_g8_6, p_g8_7, p_g8_8, p_g8_9, p_g8_10,
    p_g8_11, p_g8_12, p_g8_13, p_g8_14, p_g8_15, p_g8_16, p_g9_1, p_g9_2, p_g9_3, p_g9_4, p_g9_5, p_g9_6,
    p_g9_7, p_g9_8, p_g9_9, p_g9_10, p_g9_11, p_g9_12, p_g9_13, p_g9_14, p_g9_15, p_g9_16, p_g10_1, p_g10_2,
    p_g10_3, p_g10_4, p_g10_5, p_g10_6, p_g10_7, p_g10_8, p_g10_9, p_g10_10, p_g10_11, p_g10_12, p_g10_13, p_g10_14,
    p_g10_15, p_g10_16, p_g11_1, p_g11_2, p_g11_3, p_g11_4, p_g11_5, p_g11_6, p_g11_7, p_g11_8, p_g11_9, p_g11_10,
    p_g11_11, p_g11_12, p_g11_13, p_g11_14, p_g11_15, p_g11_16, p_g12_1, p_g12_2, p_g12_3, p_g12_4, p_g12_5, p_g12_6,
    p_g12_7, p_g12_8, p_g12_9, p_g12_10, p_g12_11, p_g12_12, p_g12_13, p_g12_14, p_g12_15, p_g12_16, p_d1, p_d2,
    p_d3, p_info, p_peak, p_beat, p_bars, p_wlamp, p_orig, p_wl, p_wl2, p_fxn, p_ml, p_l1,
    p_l2, p_l3, p_l4, p_l5, p_l6, p_l7, p_l8, p_l9, p_l10, p_l11, p_l12, p_l13,
    p_l14, p_l15, p_l16, p_pl1, p_pl2, p_pl3, p_pl4, p_pl5, p_pl6, p_pl7, p_pl8, p_pl9,
    p_pl10, p_pl11, p_pl12, p_pl13, p_pl14, p_pl15, p_pl16, p_sl1, p_sl2, p_sl3, p_sl4, p_sl5,
    p_sl6, p_sl7, p_sl8, p_sl9, p_sl10, p_sl11, p_sl12, p_sl13, p_sl14, p_sl15, p_sl16, p_at1,
    p_at2, p_at3, p_at4, p_at5, p_at6, p_at7, p_at8, p_at9, p_at10, p_at11, p_at12, p_learn,
    p_pad0, p_pad1, p_pad2, p_pad3, p_pad4, p_pad5, p_pad6, p_pad7, p_pad8, p_pad9, p_bend, Count,
};
constexpr int kSounds = 10, kDrums = 8, kParts = kSounds + 2, kAccent = kSounds, kSynthAccent = kSounds + 1;
constexpr int kKnobs = 10, kCommon = 6, kStepLanes = 5, kPart = p_p2_pitch - p_p1_pitch;     // a part's parameter = Part 1's twin + part * kPart
constexpr int kSynthKnobs = kKnobs - kCommon;
constexpr int kSoundCount = 124;
constexpr int kSound[kSoundCount] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 264, 265, 266, 267, 268, 269, 270, 271};
constexpr const char* kSegChars = " 0123456789AbCdEFGHiJLnoPrStUuy-=";
constexpr const char* kSegDots = "AbCdPSFG01";
constexpr int kTimes = 16, kRolls = 6, kLanes = 19, kGates = 16, kGlides = 11;
constexpr const char* kTimeText[] = {"1/4", "1/3", "1/2", "2/3", "3/4", "1", "1.33", "1.5", "2", "2.5", "3", "4", "5", "6", "7", "8"};
constexpr const char* kRollText[] = {"1", "2", "3", "4", "6", "8"};
constexpr const char* kGateText[] = {"1/4", "1/2", "3/4", "1", "1.5", "2", "3", "4", "6", "8", "12", "16", "24", "32", "48", "64"};
constexpr const char* kGlideText[] = {"0", "1/4", "1/2", "1", "2", "4", "8", "16", "32", "64", "128"};
constexpr const char* kLaneText[] = {"Level", "Note", "Gate", "Roll", "Chance", "P/Glide", "EG Time", "Level", "Pan", "Amp EG", "Effect", "Cutoff", "Reso", "EG Int", "Drive", "Dly Depth", "Dly Time", "FX Edit 1", "FX Edit 2"};
constexpr const char* kKnobText[] = {"Pitch", "EG Time", "Level", "Pan", "Amp EG", "Effect", "Cutoff", "Resonance", "EG Int", "Drive"};
constexpr const char* kPartText[] = {"Part 1", "Part 2", "Part 3", "Part 4", "Part 5A", "Part 5B", "Part 6A", "Part 6B", "Synth 1", "Synth 2", "Drum Acc", "Synth Acc"};
constexpr const char* kUnit[] = {"%", "", "", "%", "", "st", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "%", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "st"};
inline void declare(mpc::Plugin& p)
{
    p.addParam(mpc::floatParam("volume", "Volume", 0.0, 100.0, 80.0, "", 0));
    p.addParam(mpc::intParam("pattern", "Pattern", 1, 64, 1));
    p.addParam(mpc::intParam("tempo", "Tempo", 19, 300, 19));
    p.addParam(mpc::intParam("swing", "Swing", 50, 75, 50));
    p.addParam(mpc::choiceParam("scale", "Scale", {"16 x 1/16", "16 x 1/32", "12 x Triplet", "12 x 16T"}, 0));
    p.addParam(mpc::intParam("trans", "Transpose", -24, 24, 0));
    p.addParam(mpc::intParam("ddep", "Delay Depth", 0, 127, 0));
    p.addParam(mpc::intParam("dtime", "Delay Time", 0, 127, 76));
    p.addParam(mpc::boolParam("dsync", "Delay Sync", true));
    p.addParam(mpc::boolParam("dmot", "Delay Motion", false));
    p.addParam(mpc::choiceParam("fxtype", "Effect Type", {"Reverb", "Fla/Chorus", "Phaser", "Ring Mod", "Pitch Shft", "Compressor", "Distortion", "Decimator", "Resonator", "Filter", "Mod Delay"}, 0));
    p.addParam(mpc::intParam("edit1", "Effect Edit 1", 0, 127, 64));
    p.addParam(mpc::intParam("edit2", "Effect Edit 2", 0, 127, 64));
    p.addParam(mpc::boolParam("fxmot", "Effect Motion", false));
    p.addParam(mpc::intParam("acc", "Drum Accent", 0, 127, 64));
    p.addParam(mpc::intParam("acclen", "D Accent Last Step", 1, 64, 16));
    p.addParam(mpc::intParam("sacc", "Synth Accent", 0, 127, 64));
    p.addParam(mpc::intParam("sacclen", "S Accent Last Step", 1, 64, 16));
    p.addParam(mpc::choiceParam("rtype", "Roll Type", {"2", "3", "4"}, 0));
    p.addParam(mpc::floatParam("dial", "Dial", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::choiceParam("mode", "Mode", {"Pattern", "Song", "Global", "MIDI"}, 0));
    p.addParam(mpc::intParam("row", "Row", 1, 5, 1));
    p.addParam(mpc::boolParam("play", "Play", false));
    p.addParam(mpc::boolParam("rec", "Record", false));
    p.addParam(mpc::boolParam("stop", "Stop", false));
    p.addParam(mpc::boolParam("tap", "Tap / Rest", false));
    p.addParam(mpc::boolParam("roll", "Roll", false));
    p.addParam(mpc::boolParam("up", "Row Up", false));
    p.addParam(mpc::boolParam("down", "Row Down", false));
    p.addParam(mpc::boolParam("write", "Write", false));
    p.addParam(mpc::boolParam("patset", "Pattern Set", false));
    p.addParam(mpc::boolParam("keyb", "Keyboard", false));
    p.addParam(mpc::boolParam("shift", "Shift", false));
    p.addParam(mpc::boolParam("left", "Select Left", false));
    p.addParam(mpc::boolParam("right", "Select Right", false));
    p.addParam(mpc::choiceParam("metro", "Metronome", {"Off", "Recording", "On"}, 0));
    p.addParam(mpc::choiceParam("start", "Start", {"With MPC", "By Hand"}, 0));
    p.addParam(mpc::boolParam("protect", "Protect", false));
    p.addParam(mpc::boolParam("follow", "Follow", false));
    p.addParam(mpc::choiceParam("notes", "MIDI Notes", {"Pads", "Classic", "Chromatic", "Patterns", "Mutes", "Transpose"}, 0));
    p.addParam(mpc::intParam("chan", "MIDI Channel", 0, 16, 0));
    p.addParam(mpc::floatParam("velo", "Velocity", 0.0, 100.0, 70.0, "", 0));
    p.addParam(mpc::choiceParam("knobs", "Knobs", {"Follow Pads", "Stay"}, 0));
    p.addParam(mpc::intParam("base", "First Pad", 0, 96, 36));
    p.addParam(mpc::intParam("view", "Bar", 1, 4, 1));
    p.addParam(mpc::intParam("bank", "Pattern Bank", 1, 4, 1));
    p.addParam(mpc::intParam("octave", "Keyboard Octave", -2, 2, 0));
    p.addParam(mpc::boolParam("song", "Song", false));
    p.addParam(mpc::intParam("songpos", "Song Position", 1, 64, 1));
    p.addParam(mpc::intParam("sview", "Song Page", 1, 4, 1));
    p.addParam(mpc::choiceParam("slane", "Song Lane", {"Pattern", "Repeats", "Tune Ofs"}, 0));
    p.addParam(mpc::floatParam("sf1", "Song Fader 1", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf2", "Song Fader 2", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf3", "Song Fader 3", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf4", "Song Fader 4", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf5", "Song Fader 5", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf6", "Song Fader 6", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf7", "Song Fader 7", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf8", "Song Fader 8", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf9", "Song Fader 9", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf10", "Song Fader 10", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf11", "Song Fader 11", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf12", "Song Fader 12", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf13", "Song Fader 13", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf14", "Song Fader 14", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf15", "Song Fader 15", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf16", "Song Fader 16", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::boolParam("sk1", "Song Key 1", false));
    p.addParam(mpc::boolParam("sk2", "Song Key 2", false));
    p.addParam(mpc::boolParam("sk3", "Song Key 3", false));
    p.addParam(mpc::boolParam("sk4", "Song Key 4", false));
    p.addParam(mpc::boolParam("sk5", "Song Key 5", false));
    p.addParam(mpc::boolParam("sk6", "Song Key 6", false));
    p.addParam(mpc::boolParam("sk7", "Song Key 7", false));
    p.addParam(mpc::boolParam("sk8", "Song Key 8", false));
    p.addParam(mpc::boolParam("sk9", "Song Key 9", false));
    p.addParam(mpc::boolParam("sk10", "Song Key 10", false));
    p.addParam(mpc::boolParam("sk11", "Song Key 11", false));
    p.addParam(mpc::boolParam("sk12", "Song Key 12", false));
    p.addParam(mpc::boolParam("sk13", "Song Key 13", false));
    p.addParam(mpc::boolParam("sk14", "Song Key 14", false));
    p.addParam(mpc::boolParam("sk15", "Song Key 15", false));
    p.addParam(mpc::boolParam("sk16", "Song Key 16", false));
    p.addParam(mpc::choiceParam("part", "Part", {"Part 1", "Part 2", "Part 3", "Part 4", "Part 5A", "Part 5B", "Part 6A", "Part 6B", "Synth 1", "Synth 2", "Drum Acc", "Synth Acc"}, 0));
    p.addParam(mpc::boolParam("solo", "Solo", false));
    p.addParam(mpc::boolParam("mutek", "Mute Keys", false));
    p.addParam(mpc::intParam("e_pitch", "Part Pitch", -64, 63, 0));
    p.addParam(mpc::intParam("e_egt", "Part EG Time", 0, 127, 127));
    p.addParam(mpc::intParam("e_level", "Part Level", 0, 127, 100));
    p.addParam(mpc::intParam("e_pan", "Part Pan", -64, 63, 0));
    p.addParam(mpc::choiceParam("e_aeg", "Part Amp EG", {"Decay", "Held"}, 0));
    p.addParam(mpc::choiceParam("e_fx", "Part Effect", {"Off", "On"}, 0));
    p.addParam(mpc::intParam("e_cut", "Part Cutoff", 0, 127, 100));
    p.addParam(mpc::intParam("e_res", "Part Resonance", 0, 127, 20));
    p.addParam(mpc::intParam("e_egi", "Part EG Int", -64, 63, 20));
    p.addParam(mpc::intParam("e_drv", "Part Drive", 0, 127, 0));
    p.addParam(mpc::intParam("e_wave", "Part Wave", 0, 120, 0));
    p.addParam(mpc::intParam("e_len", "Part Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("e_mute", "Part Mute", false));
    p.addParam(mpc::choiceParam("lane", "Lane", {"Level", "Note", "Gate", "Roll", "Chance", "P/Glide", "EG Time", "Level", "Pan", "Amp EG", "Effect", "Cutoff", "Reso", "EG Int", "Drive", "Dly Depth", "Dly Time", "FX Edit 1", "FX Edit 2"}, 0));
    p.addParam(mpc::boolParam("kw", "Wave Key", false));
    p.addParam(mpc::boolParam("km", "Motion Key", false));
    p.addParam(mpc::boolParam("kfx", "Effect Type Key", false));
    p.addParam(mpc::boolParam("ka", "Amp EG Key", false));
    p.addParam(mpc::boolParam("prev", "Part Before", false));
    p.addParam(mpc::boolParam("next", "Part After", false));
    p.addParam(mpc::boolParam("st1", "Step 1", false));
    p.addParam(mpc::boolParam("st2", "Step 2", false));
    p.addParam(mpc::boolParam("st3", "Step 3", false));
    p.addParam(mpc::boolParam("st4", "Step 4", false));
    p.addParam(mpc::boolParam("st5", "Step 5", false));
    p.addParam(mpc::boolParam("st6", "Step 6", false));
    p.addParam(mpc::boolParam("st7", "Step 7", false));
    p.addParam(mpc::boolParam("st8", "Step 8", false));
    p.addParam(mpc::boolParam("st9", "Step 9", false));
    p.addParam(mpc::boolParam("st10", "Step 10", false));
    p.addParam(mpc::boolParam("st11", "Step 11", false));
    p.addParam(mpc::boolParam("st12", "Step 12", false));
    p.addParam(mpc::boolParam("st13", "Step 13", false));
    p.addParam(mpc::boolParam("st14", "Step 14", false));
    p.addParam(mpc::boolParam("st15", "Step 15", false));
    p.addParam(mpc::boolParam("st16", "Step 16", false));
    p.addParam(mpc::floatParam("f1", "Fader 1", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f2", "Fader 2", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f3", "Fader 3", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f4", "Fader 4", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f5", "Fader 5", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f6", "Fader 6", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f7", "Fader 7", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f8", "Fader 8", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f9", "Fader 9", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f10", "Fader 10", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f11", "Fader 11", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f12", "Fader 12", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f13", "Fader 13", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f14", "Fader 14", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f15", "Fader 15", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f16", "Fader 16", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::boolParam("pk1", "Part Key 1", false));
    p.addParam(mpc::boolParam("pk2", "Part Key 2", false));
    p.addParam(mpc::boolParam("pk3", "Part Key 3", false));
    p.addParam(mpc::boolParam("pk4", "Part Key 4", false));
    p.addParam(mpc::boolParam("pk5", "Part Key 5", false));
    p.addParam(mpc::boolParam("pk6", "Part Key 6", false));
    p.addParam(mpc::boolParam("pk7", "Part Key 7", false));
    p.addParam(mpc::boolParam("pk8", "Part Key 8", false));
    p.addParam(mpc::boolParam("pk9", "Part Key 9", false));
    p.addParam(mpc::boolParam("pk10", "Part Key 10", false));
    p.addParam(mpc::boolParam("pk11", "Part Key 11", false));
    p.addParam(mpc::boolParam("pk12", "Part Key 12", false));
    p.addParam(mpc::boolParam("pk13", "Part Key 13", false));
    p.addParam(mpc::boolParam("pk14", "Part Key 14", false));
    p.addParam(mpc::boolParam("pk15", "Part Key 15", false));
    p.addParam(mpc::boolParam("pk16", "Part Key 16", false));
    p.addParam(mpc::intParam("p1_pitch", "1 Pitch", -64, 63, 0));
    p.addParam(mpc::intParam("p1_egt", "1 EG Time", 0, 127, 127));
    p.addParam(mpc::intParam("p1_level", "1 Level", 0, 127, 100));
    p.addParam(mpc::intParam("p1_pan", "1 Pan", -64, 63, 0));
    p.addParam(mpc::choiceParam("p1_aeg", "1 Amp EG", {"Decay", "Held"}, 0));
    p.addParam(mpc::choiceParam("p1_fx", "1 Effect", {"Off", "On"}, 0));
    p.addParam(mpc::choiceParam("p1_wave", "1 Wave", {"Kick Deep", "Kick Punch", "Kick Hard", "Kick Soft", "Kick Tight", "Kick Long", "Kick Click", "Kick Boom", "Kick Knock", "Kick Thud", "Kick Snap", "Kick Round", "Kick Drive", "Kick Fall", "Snr Dry", "Snr Wide", "Snr Snap", "Snr Fat", "Snr Crisp", "Snr Low", "Snr High", "Snr Long", "Snr Brush", "Snr Ring", "Snr Paper", "Snr Gate", "Snr Buzz", "Snr Air", "Rim Tick", "Rim Deep", "Clap Room", "Clap Short", "Clap Wide", "Clap Thin", "Clap Crowd", "Clap Dark", "Hat Closed", "Hat Tight", "Hat Open", "Hat Soft", "Hat Tin", "Hat Dust", "Hat Wire", "Hat Half", "Hat Loose", "Hat Sharp", "Hat Sizzle", "Hat Chick", "Hat Glass", "Hat Grit", "Cym Crash", "Cym Dark", "Cym Trash", "Cym Gong", "Cym Ride", "Cym Bell", "Cym Splash", "Cym Swell", "Tom Floor", "Tom Low", "Tom Mid", "Tom High", "Tom Top", "Tom Skin", "Tom Drop", "Tom Box", "Tom Sub", "Tom Roto", "Conga Lo", "Conga Hi", "Conga Slap", "Bongo Lo", "Bongo Hi", "Timbale", "Agogo Lo", "Agogo Hi", "Cowbell", "Gamelan", "Marimba", "Vibe", "Chime", "Triangle", "Kalimba", "Steel", "Clay Pot", "Udu", "Tabla Lo", "Tabla Hi", "Taiko", "Frame", "Claves", "Wood Hi", "Wood Lo", "Tick", "Stick", "Pipe", "Shaker", "Cabasa", "Maraca", "Guiro", "Tambour", "Sleigh", "Zap", "Laser", "Blip", "Drop", "Square", "Rise", "Pew", "FM Knock", "FM Metal", "FM Bell", "FM Buzz", "FM Drip", "Rev Kick", "Rev Snr", "Rev Cym", "Rev Clap", "Scr Baby", "Scr Quick", "Scr Slow"}, 1));
    p.addParam(mpc::choiceParam("p1_mot", "1 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("p1_len", "1 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("p1_roll", "1 Roll", false));
    p.addParam(mpc::boolParam("p1_mute", "1 Mute", false));
    p.addParam(mpc::intParam("p2_pitch", "2 Pitch", -64, 63, 0));
    p.addParam(mpc::intParam("p2_egt", "2 EG Time", 0, 127, 127));
    p.addParam(mpc::intParam("p2_level", "2 Level", 0, 127, 100));
    p.addParam(mpc::intParam("p2_pan", "2 Pan", -64, 63, 0));
    p.addParam(mpc::choiceParam("p2_aeg", "2 Amp EG", {"Decay", "Held"}, 0));
    p.addParam(mpc::choiceParam("p2_fx", "2 Effect", {"Off", "On"}, 0));
    p.addParam(mpc::choiceParam("p2_wave", "2 Wave", {"Kick Deep", "Kick Punch", "Kick Hard", "Kick Soft", "Kick Tight", "Kick Long", "Kick Click", "Kick Boom", "Kick Knock", "Kick Thud", "Kick Snap", "Kick Round", "Kick Drive", "Kick Fall", "Snr Dry", "Snr Wide", "Snr Snap", "Snr Fat", "Snr Crisp", "Snr Low", "Snr High", "Snr Long", "Snr Brush", "Snr Ring", "Snr Paper", "Snr Gate", "Snr Buzz", "Snr Air", "Rim Tick", "Rim Deep", "Clap Room", "Clap Short", "Clap Wide", "Clap Thin", "Clap Crowd", "Clap Dark", "Hat Closed", "Hat Tight", "Hat Open", "Hat Soft", "Hat Tin", "Hat Dust", "Hat Wire", "Hat Half", "Hat Loose", "Hat Sharp", "Hat Sizzle", "Hat Chick", "Hat Glass", "Hat Grit", "Cym Crash", "Cym Dark", "Cym Trash", "Cym Gong", "Cym Ride", "Cym Bell", "Cym Splash", "Cym Swell", "Tom Floor", "Tom Low", "Tom Mid", "Tom High", "Tom Top", "Tom Skin", "Tom Drop", "Tom Box", "Tom Sub", "Tom Roto", "Conga Lo", "Conga Hi", "Conga Slap", "Bongo Lo", "Bongo Hi", "Timbale", "Agogo Lo", "Agogo Hi", "Cowbell", "Gamelan", "Marimba", "Vibe", "Chime", "Triangle", "Kalimba", "Steel", "Clay Pot", "Udu", "Tabla Lo", "Tabla Hi", "Taiko", "Frame", "Claves", "Wood Hi", "Wood Lo", "Tick", "Stick", "Pipe", "Shaker", "Cabasa", "Maraca", "Guiro", "Tambour", "Sleigh", "Zap", "Laser", "Blip", "Drop", "Square", "Rise", "Pew", "FM Knock", "FM Metal", "FM Bell", "FM Buzz", "FM Drip", "Rev Kick", "Rev Snr", "Rev Cym", "Rev Clap", "Scr Baby", "Scr Quick", "Scr Slow"}, 15));
    p.addParam(mpc::choiceParam("p2_mot", "2 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("p2_len", "2 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("p2_roll", "2 Roll", false));
    p.addParam(mpc::boolParam("p2_mute", "2 Mute", false));
    p.addParam(mpc::intParam("p3_pitch", "3 Pitch", -64, 63, 0));
    p.addParam(mpc::intParam("p3_egt", "3 EG Time", 0, 127, 127));
    p.addParam(mpc::intParam("p3_level", "3 Level", 0, 127, 100));
    p.addParam(mpc::intParam("p3_pan", "3 Pan", -64, 63, 0));
    p.addParam(mpc::choiceParam("p3_aeg", "3 Amp EG", {"Decay", "Held"}, 0));
    p.addParam(mpc::choiceParam("p3_fx", "3 Effect", {"Off", "On"}, 0));
    p.addParam(mpc::choiceParam("p3_wave", "3 Wave", {"Kick Deep", "Kick Punch", "Kick Hard", "Kick Soft", "Kick Tight", "Kick Long", "Kick Click", "Kick Boom", "Kick Knock", "Kick Thud", "Kick Snap", "Kick Round", "Kick Drive", "Kick Fall", "Snr Dry", "Snr Wide", "Snr Snap", "Snr Fat", "Snr Crisp", "Snr Low", "Snr High", "Snr Long", "Snr Brush", "Snr Ring", "Snr Paper", "Snr Gate", "Snr Buzz", "Snr Air", "Rim Tick", "Rim Deep", "Clap Room", "Clap Short", "Clap Wide", "Clap Thin", "Clap Crowd", "Clap Dark", "Hat Closed", "Hat Tight", "Hat Open", "Hat Soft", "Hat Tin", "Hat Dust", "Hat Wire", "Hat Half", "Hat Loose", "Hat Sharp", "Hat Sizzle", "Hat Chick", "Hat Glass", "Hat Grit", "Cym Crash", "Cym Dark", "Cym Trash", "Cym Gong", "Cym Ride", "Cym Bell", "Cym Splash", "Cym Swell", "Tom Floor", "Tom Low", "Tom Mid", "Tom High", "Tom Top", "Tom Skin", "Tom Drop", "Tom Box", "Tom Sub", "Tom Roto", "Conga Lo", "Conga Hi", "Conga Slap", "Bongo Lo", "Bongo Hi", "Timbale", "Agogo Lo", "Agogo Hi", "Cowbell", "Gamelan", "Marimba", "Vibe", "Chime", "Triangle", "Kalimba", "Steel", "Clay Pot", "Udu", "Tabla Lo", "Tabla Hi", "Taiko", "Frame", "Claves", "Wood Hi", "Wood Lo", "Tick", "Stick", "Pipe", "Shaker", "Cabasa", "Maraca", "Guiro", "Tambour", "Sleigh", "Zap", "Laser", "Blip", "Drop", "Square", "Rise", "Pew", "FM Knock", "FM Metal", "FM Bell", "FM Buzz", "FM Drip", "Rev Kick", "Rev Snr", "Rev Cym", "Rev Clap", "Scr Baby", "Scr Quick", "Scr Slow"}, 36));
    p.addParam(mpc::choiceParam("p3_mot", "3 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("p3_len", "3 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("p3_roll", "3 Roll", false));
    p.addParam(mpc::boolParam("p3_mute", "3 Mute", false));
    p.addParam(mpc::intParam("p4_pitch", "4 Pitch", -64, 63, 0));
    p.addParam(mpc::intParam("p4_egt", "4 EG Time", 0, 127, 127));
    p.addParam(mpc::intParam("p4_level", "4 Level", 0, 127, 100));
    p.addParam(mpc::intParam("p4_pan", "4 Pan", -64, 63, 0));
    p.addParam(mpc::choiceParam("p4_aeg", "4 Amp EG", {"Decay", "Held"}, 0));
    p.addParam(mpc::choiceParam("p4_fx", "4 Effect", {"Off", "On"}, 0));
    p.addParam(mpc::choiceParam("p4_wave", "4 Wave", {"Kick Deep", "Kick Punch", "Kick Hard", "Kick Soft", "Kick Tight", "Kick Long", "Kick Click", "Kick Boom", "Kick Knock", "Kick Thud", "Kick Snap", "Kick Round", "Kick Drive", "Kick Fall", "Snr Dry", "Snr Wide", "Snr Snap", "Snr Fat", "Snr Crisp", "Snr Low", "Snr High", "Snr Long", "Snr Brush", "Snr Ring", "Snr Paper", "Snr Gate", "Snr Buzz", "Snr Air", "Rim Tick", "Rim Deep", "Clap Room", "Clap Short", "Clap Wide", "Clap Thin", "Clap Crowd", "Clap Dark", "Hat Closed", "Hat Tight", "Hat Open", "Hat Soft", "Hat Tin", "Hat Dust", "Hat Wire", "Hat Half", "Hat Loose", "Hat Sharp", "Hat Sizzle", "Hat Chick", "Hat Glass", "Hat Grit", "Cym Crash", "Cym Dark", "Cym Trash", "Cym Gong", "Cym Ride", "Cym Bell", "Cym Splash", "Cym Swell", "Tom Floor", "Tom Low", "Tom Mid", "Tom High", "Tom Top", "Tom Skin", "Tom Drop", "Tom Box", "Tom Sub", "Tom Roto", "Conga Lo", "Conga Hi", "Conga Slap", "Bongo Lo", "Bongo Hi", "Timbale", "Agogo Lo", "Agogo Hi", "Cowbell", "Gamelan", "Marimba", "Vibe", "Chime", "Triangle", "Kalimba", "Steel", "Clay Pot", "Udu", "Tabla Lo", "Tabla Hi", "Taiko", "Frame", "Claves", "Wood Hi", "Wood Lo", "Tick", "Stick", "Pipe", "Shaker", "Cabasa", "Maraca", "Guiro", "Tambour", "Sleigh", "Zap", "Laser", "Blip", "Drop", "Square", "Rise", "Pew", "FM Knock", "FM Metal", "FM Bell", "FM Buzz", "FM Drip", "Rev Kick", "Rev Snr", "Rev Cym", "Rev Clap", "Scr Baby", "Scr Quick", "Scr Slow"}, 38));
    p.addParam(mpc::choiceParam("p4_mot", "4 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("p4_len", "4 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("p4_roll", "4 Roll", false));
    p.addParam(mpc::boolParam("p4_mute", "4 Mute", false));
    p.addParam(mpc::intParam("p5a_pitch", "5A Pitch", -64, 63, 0));
    p.addParam(mpc::intParam("p5a_egt", "5A EG Time", 0, 127, 127));
    p.addParam(mpc::intParam("p5a_level", "5A Level", 0, 127, 100));
    p.addParam(mpc::intParam("p5a_pan", "5A Pan", -64, 63, 0));
    p.addParam(mpc::choiceParam("p5a_aeg", "5A Amp EG", {"Decay", "Held"}, 0));
    p.addParam(mpc::choiceParam("p5a_fx", "5A Effect", {"Off", "On"}, 0));
    p.addParam(mpc::choiceParam("p5a_wave", "5A Wave", {"Kick Deep", "Kick Punch", "Kick Hard", "Kick Soft", "Kick Tight", "Kick Long", "Kick Click", "Kick Boom", "Kick Knock", "Kick Thud", "Kick Snap", "Kick Round", "Kick Drive", "Kick Fall", "Snr Dry", "Snr Wide", "Snr Snap", "Snr Fat", "Snr Crisp", "Snr Low", "Snr High", "Snr Long", "Snr Brush", "Snr Ring", "Snr Paper", "Snr Gate", "Snr Buzz", "Snr Air", "Rim Tick", "Rim Deep", "Clap Room", "Clap Short", "Clap Wide", "Clap Thin", "Clap Crowd", "Clap Dark", "Hat Closed", "Hat Tight", "Hat Open", "Hat Soft", "Hat Tin", "Hat Dust", "Hat Wire", "Hat Half", "Hat Loose", "Hat Sharp", "Hat Sizzle", "Hat Chick", "Hat Glass", "Hat Grit", "Cym Crash", "Cym Dark", "Cym Trash", "Cym Gong", "Cym Ride", "Cym Bell", "Cym Splash", "Cym Swell", "Tom Floor", "Tom Low", "Tom Mid", "Tom High", "Tom Top", "Tom Skin", "Tom Drop", "Tom Box", "Tom Sub", "Tom Roto", "Conga Lo", "Conga Hi", "Conga Slap", "Bongo Lo", "Bongo Hi", "Timbale", "Agogo Lo", "Agogo Hi", "Cowbell", "Gamelan", "Marimba", "Vibe", "Chime", "Triangle", "Kalimba", "Steel", "Clay Pot", "Udu", "Tabla Lo", "Tabla Hi", "Taiko", "Frame", "Claves", "Wood Hi", "Wood Lo", "Tick", "Stick", "Pipe", "Shaker", "Cabasa", "Maraca", "Guiro", "Tambour", "Sleigh", "Zap", "Laser", "Blip", "Drop", "Square", "Rise", "Pew", "FM Knock", "FM Metal", "FM Bell", "FM Buzz", "FM Drip", "Rev Kick", "Rev Snr", "Rev Cym", "Rev Clap", "Scr Baby", "Scr Quick", "Scr Slow"}, 30));
    p.addParam(mpc::choiceParam("p5a_mot", "5A Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("p5a_len", "5A Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("p5a_roll", "5A Roll", false));
    p.addParam(mpc::boolParam("p5a_mute", "5A Mute", false));
    p.addParam(mpc::intParam("p5b_pitch", "5B Pitch", -64, 63, 0));
    p.addParam(mpc::intParam("p5b_egt", "5B EG Time", 0, 127, 127));
    p.addParam(mpc::intParam("p5b_level", "5B Level", 0, 127, 100));
    p.addParam(mpc::intParam("p5b_pan", "5B Pan", -64, 63, 0));
    p.addParam(mpc::choiceParam("p5b_aeg", "5B Amp EG", {"Decay", "Held"}, 0));
    p.addParam(mpc::choiceParam("p5b_fx", "5B Effect", {"Off", "On"}, 0));
    p.addParam(mpc::choiceParam("p5b_wave", "5B Wave", {"Kick Deep", "Kick Punch", "Kick Hard", "Kick Soft", "Kick Tight", "Kick Long", "Kick Click", "Kick Boom", "Kick Knock", "Kick Thud", "Kick Snap", "Kick Round", "Kick Drive", "Kick Fall", "Snr Dry", "Snr Wide", "Snr Snap", "Snr Fat", "Snr Crisp", "Snr Low", "Snr High", "Snr Long", "Snr Brush", "Snr Ring", "Snr Paper", "Snr Gate", "Snr Buzz", "Snr Air", "Rim Tick", "Rim Deep", "Clap Room", "Clap Short", "Clap Wide", "Clap Thin", "Clap Crowd", "Clap Dark", "Hat Closed", "Hat Tight", "Hat Open", "Hat Soft", "Hat Tin", "Hat Dust", "Hat Wire", "Hat Half", "Hat Loose", "Hat Sharp", "Hat Sizzle", "Hat Chick", "Hat Glass", "Hat Grit", "Cym Crash", "Cym Dark", "Cym Trash", "Cym Gong", "Cym Ride", "Cym Bell", "Cym Splash", "Cym Swell", "Tom Floor", "Tom Low", "Tom Mid", "Tom High", "Tom Top", "Tom Skin", "Tom Drop", "Tom Box", "Tom Sub", "Tom Roto", "Conga Lo", "Conga Hi", "Conga Slap", "Bongo Lo", "Bongo Hi", "Timbale", "Agogo Lo", "Agogo Hi", "Cowbell", "Gamelan", "Marimba", "Vibe", "Chime", "Triangle", "Kalimba", "Steel", "Clay Pot", "Udu", "Tabla Lo", "Tabla Hi", "Taiko", "Frame", "Claves", "Wood Hi", "Wood Lo", "Tick", "Stick", "Pipe", "Shaker", "Cabasa", "Maraca", "Guiro", "Tambour", "Sleigh", "Zap", "Laser", "Blip", "Drop", "Square", "Rise", "Pew", "FM Knock", "FM Metal", "FM Bell", "FM Buzz", "FM Drip", "Rev Kick", "Rev Snr", "Rev Cym", "Rev Clap", "Scr Baby", "Scr Quick", "Scr Slow"}, 28));
    p.addParam(mpc::choiceParam("p5b_mot", "5B Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("p5b_len", "5B Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("p5b_roll", "5B Roll", false));
    p.addParam(mpc::boolParam("p5b_mute", "5B Mute", false));
    p.addParam(mpc::intParam("p6a_pitch", "6A Pitch", -64, 63, 0));
    p.addParam(mpc::intParam("p6a_egt", "6A EG Time", 0, 127, 127));
    p.addParam(mpc::intParam("p6a_level", "6A Level", 0, 127, 100));
    p.addParam(mpc::intParam("p6a_pan", "6A Pan", -64, 63, 0));
    p.addParam(mpc::choiceParam("p6a_aeg", "6A Amp EG", {"Decay", "Held"}, 0));
    p.addParam(mpc::choiceParam("p6a_fx", "6A Effect", {"Off", "On"}, 0));
    p.addParam(mpc::choiceParam("p6a_wave", "6A Wave", {"Kick Deep", "Kick Punch", "Kick Hard", "Kick Soft", "Kick Tight", "Kick Long", "Kick Click", "Kick Boom", "Kick Knock", "Kick Thud", "Kick Snap", "Kick Round", "Kick Drive", "Kick Fall", "Snr Dry", "Snr Wide", "Snr Snap", "Snr Fat", "Snr Crisp", "Snr Low", "Snr High", "Snr Long", "Snr Brush", "Snr Ring", "Snr Paper", "Snr Gate", "Snr Buzz", "Snr Air", "Rim Tick", "Rim Deep", "Clap Room", "Clap Short", "Clap Wide", "Clap Thin", "Clap Crowd", "Clap Dark", "Hat Closed", "Hat Tight", "Hat Open", "Hat Soft", "Hat Tin", "Hat Dust", "Hat Wire", "Hat Half", "Hat Loose", "Hat Sharp", "Hat Sizzle", "Hat Chick", "Hat Glass", "Hat Grit", "Cym Crash", "Cym Dark", "Cym Trash", "Cym Gong", "Cym Ride", "Cym Bell", "Cym Splash", "Cym Swell", "Tom Floor", "Tom Low", "Tom Mid", "Tom High", "Tom Top", "Tom Skin", "Tom Drop", "Tom Box", "Tom Sub", "Tom Roto", "Conga Lo", "Conga Hi", "Conga Slap", "Bongo Lo", "Bongo Hi", "Timbale", "Agogo Lo", "Agogo Hi", "Cowbell", "Gamelan", "Marimba", "Vibe", "Chime", "Triangle", "Kalimba", "Steel", "Clay Pot", "Udu", "Tabla Lo", "Tabla Hi", "Taiko", "Frame", "Claves", "Wood Hi", "Wood Lo", "Tick", "Stick", "Pipe", "Shaker", "Cabasa", "Maraca", "Guiro", "Tambour", "Sleigh", "Zap", "Laser", "Blip", "Drop", "Square", "Rise", "Pew", "FM Knock", "FM Metal", "FM Bell", "FM Buzz", "FM Drip", "Rev Kick", "Rev Snr", "Rev Cym", "Rev Clap", "Scr Baby", "Scr Quick", "Scr Slow"}, 59));
    p.addParam(mpc::choiceParam("p6a_mot", "6A Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("p6a_len", "6A Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("p6a_roll", "6A Roll", false));
    p.addParam(mpc::boolParam("p6a_mute", "6A Mute", false));
    p.addParam(mpc::intParam("p6b_pitch", "6B Pitch", -64, 63, 0));
    p.addParam(mpc::intParam("p6b_egt", "6B EG Time", 0, 127, 127));
    p.addParam(mpc::intParam("p6b_level", "6B Level", 0, 127, 100));
    p.addParam(mpc::intParam("p6b_pan", "6B Pan", -64, 63, 0));
    p.addParam(mpc::choiceParam("p6b_aeg", "6B Amp EG", {"Decay", "Held"}, 0));
    p.addParam(mpc::choiceParam("p6b_fx", "6B Effect", {"Off", "On"}, 0));
    p.addParam(mpc::choiceParam("p6b_wave", "6B Wave", {"Kick Deep", "Kick Punch", "Kick Hard", "Kick Soft", "Kick Tight", "Kick Long", "Kick Click", "Kick Boom", "Kick Knock", "Kick Thud", "Kick Snap", "Kick Round", "Kick Drive", "Kick Fall", "Snr Dry", "Snr Wide", "Snr Snap", "Snr Fat", "Snr Crisp", "Snr Low", "Snr High", "Snr Long", "Snr Brush", "Snr Ring", "Snr Paper", "Snr Gate", "Snr Buzz", "Snr Air", "Rim Tick", "Rim Deep", "Clap Room", "Clap Short", "Clap Wide", "Clap Thin", "Clap Crowd", "Clap Dark", "Hat Closed", "Hat Tight", "Hat Open", "Hat Soft", "Hat Tin", "Hat Dust", "Hat Wire", "Hat Half", "Hat Loose", "Hat Sharp", "Hat Sizzle", "Hat Chick", "Hat Glass", "Hat Grit", "Cym Crash", "Cym Dark", "Cym Trash", "Cym Gong", "Cym Ride", "Cym Bell", "Cym Splash", "Cym Swell", "Tom Floor", "Tom Low", "Tom Mid", "Tom High", "Tom Top", "Tom Skin", "Tom Drop", "Tom Box", "Tom Sub", "Tom Roto", "Conga Lo", "Conga Hi", "Conga Slap", "Bongo Lo", "Bongo Hi", "Timbale", "Agogo Lo", "Agogo Hi", "Cowbell", "Gamelan", "Marimba", "Vibe", "Chime", "Triangle", "Kalimba", "Steel", "Clay Pot", "Udu", "Tabla Lo", "Tabla Hi", "Taiko", "Frame", "Claves", "Wood Hi", "Wood Lo", "Tick", "Stick", "Pipe", "Shaker", "Cabasa", "Maraca", "Guiro", "Tambour", "Sleigh", "Zap", "Laser", "Blip", "Drop", "Square", "Rise", "Pew", "FM Knock", "FM Metal", "FM Bell", "FM Buzz", "FM Drip", "Rev Kick", "Rev Snr", "Rev Cym", "Rev Clap", "Scr Baby", "Scr Quick", "Scr Slow"}, 76));
    p.addParam(mpc::choiceParam("p6b_mot", "6B Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("p6b_len", "6B Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("p6b_roll", "6B Roll", false));
    p.addParam(mpc::boolParam("p6b_mute", "6B Mute", false));
    p.addParam(mpc::intParam("s1_pitch", "S1 Glide", 0, 127, 0));
    p.addParam(mpc::intParam("s1_egt", "S1 EG Time", 0, 127, 64));
    p.addParam(mpc::intParam("s1_level", "S1 Level", 0, 127, 100));
    p.addParam(mpc::intParam("s1_pan", "S1 Pan", -64, 63, 0));
    p.addParam(mpc::choiceParam("s1_aeg", "S1 Amp EG", {"Decay", "Held"}, 0));
    p.addParam(mpc::choiceParam("s1_fx", "S1 Effect", {"Off", "On"}, 0));
    p.addParam(mpc::choiceParam("s1_wave", "S1 Wave", {"Saw", "Hot Saw", "Square", "Pulse 25", "Pulse 12", "Triangle", "Sine", "Organ", "Drawbar", "Clav", "Reso Saw", "Thin Saw", "Two Saws", "Fat Saws", "Swarm", "Two Sqr", "Fat Pulse", "Soft Uni", "Sync 1", "Sync 2", "Sync 3", "Sync Sqr", "Sync Fat", "Sync Low", "FM Soft", "FM Hollow", "FM Brass", "FM Growl", "FM Glass", "FM Reed", "FM Wide", "Ring", "Oct Saw", "Oct Sqr", "Sub Saw", "Fifth Saw", "Fifth Sqr", "Three Oct", "Organ Oct", "Maj Chord", "Min Chord", "Sus Chord", "Min 7", "Maj 7", "Power", "Key Chord", "Vox Ah", "Vox Oh", "Noise", "Tune Noise"}, 0));
    p.addParam(mpc::choiceParam("s1_mot", "S1 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("s1_len", "S1 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("s1_roll", "S1 Roll", false));
    p.addParam(mpc::boolParam("s1_mute", "S1 Mute", false));
    p.addParam(mpc::intParam("s2_pitch", "S2 Glide", 0, 127, 0));
    p.addParam(mpc::intParam("s2_egt", "S2 EG Time", 0, 127, 80));
    p.addParam(mpc::intParam("s2_level", "S2 Level", 0, 127, 100));
    p.addParam(mpc::intParam("s2_pan", "S2 Pan", -64, 63, 0));
    p.addParam(mpc::choiceParam("s2_aeg", "S2 Amp EG", {"Decay", "Held"}, 0));
    p.addParam(mpc::choiceParam("s2_fx", "S2 Effect", {"Off", "On"}, 0));
    p.addParam(mpc::choiceParam("s2_wave", "S2 Wave", {"Saw", "Hot Saw", "Square", "Pulse 25", "Pulse 12", "Triangle", "Sine", "Organ", "Drawbar", "Clav", "Reso Saw", "Thin Saw", "Two Saws", "Fat Saws", "Swarm", "Two Sqr", "Fat Pulse", "Soft Uni", "Sync 1", "Sync 2", "Sync 3", "Sync Sqr", "Sync Fat", "Sync Low", "FM Soft", "FM Hollow", "FM Brass", "FM Growl", "FM Glass", "FM Reed", "FM Wide", "Ring", "Oct Saw", "Oct Sqr", "Sub Saw", "Fifth Saw", "Fifth Sqr", "Three Oct", "Organ Oct", "Maj Chord", "Min Chord", "Sus Chord", "Min 7", "Maj 7", "Power", "Key Chord", "Vox Ah", "Vox Oh", "Noise", "Tune Noise"}, 2));
    p.addParam(mpc::choiceParam("s2_mot", "S2 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("s2_len", "S2 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("s2_roll", "S2 Roll", false));
    p.addParam(mpc::boolParam("s2_mute", "S2 Mute", false));
    p.addParam(mpc::intParam("s1_cut", "S1 Cutoff", 0, 127, 100));
    p.addParam(mpc::intParam("s1_res", "S1 Resonance", 0, 127, 20));
    p.addParam(mpc::intParam("s1_egi", "S1 EG Int", -64, 63, 20));
    p.addParam(mpc::intParam("s1_drv", "S1 Drive", 0, 127, 0));
    p.addParam(mpc::intParam("s2_cut", "S2 Cutoff", 0, 127, 100));
    p.addParam(mpc::intParam("s2_res", "S2 Resonance", 0, 127, 20));
    p.addParam(mpc::intParam("s2_egi", "S2 EG Int", -64, 63, 20));
    p.addParam(mpc::intParam("s2_drv", "S2 Drive", 0, 127, 0));
    p.addParam(mpc::boolParam("ac_mute", "Drum Accent Mute", false));
    p.addParam(mpc::boolParam("sa_mute", "Synth Accent Mute", false));
    p.addParam(mpc::boolParam("g1_1", "1 Grid 1", false));
    p.addParam(mpc::boolParam("g1_2", "1 Grid 2", false));
    p.addParam(mpc::boolParam("g1_3", "1 Grid 3", false));
    p.addParam(mpc::boolParam("g1_4", "1 Grid 4", false));
    p.addParam(mpc::boolParam("g1_5", "1 Grid 5", false));
    p.addParam(mpc::boolParam("g1_6", "1 Grid 6", false));
    p.addParam(mpc::boolParam("g1_7", "1 Grid 7", false));
    p.addParam(mpc::boolParam("g1_8", "1 Grid 8", false));
    p.addParam(mpc::boolParam("g1_9", "1 Grid 9", false));
    p.addParam(mpc::boolParam("g1_10", "1 Grid 10", false));
    p.addParam(mpc::boolParam("g1_11", "1 Grid 11", false));
    p.addParam(mpc::boolParam("g1_12", "1 Grid 12", false));
    p.addParam(mpc::boolParam("g1_13", "1 Grid 13", false));
    p.addParam(mpc::boolParam("g1_14", "1 Grid 14", false));
    p.addParam(mpc::boolParam("g1_15", "1 Grid 15", false));
    p.addParam(mpc::boolParam("g1_16", "1 Grid 16", false));
    p.addParam(mpc::boolParam("g2_1", "2 Grid 1", false));
    p.addParam(mpc::boolParam("g2_2", "2 Grid 2", false));
    p.addParam(mpc::boolParam("g2_3", "2 Grid 3", false));
    p.addParam(mpc::boolParam("g2_4", "2 Grid 4", false));
    p.addParam(mpc::boolParam("g2_5", "2 Grid 5", false));
    p.addParam(mpc::boolParam("g2_6", "2 Grid 6", false));
    p.addParam(mpc::boolParam("g2_7", "2 Grid 7", false));
    p.addParam(mpc::boolParam("g2_8", "2 Grid 8", false));
    p.addParam(mpc::boolParam("g2_9", "2 Grid 9", false));
    p.addParam(mpc::boolParam("g2_10", "2 Grid 10", false));
    p.addParam(mpc::boolParam("g2_11", "2 Grid 11", false));
    p.addParam(mpc::boolParam("g2_12", "2 Grid 12", false));
    p.addParam(mpc::boolParam("g2_13", "2 Grid 13", false));
    p.addParam(mpc::boolParam("g2_14", "2 Grid 14", false));
    p.addParam(mpc::boolParam("g2_15", "2 Grid 15", false));
    p.addParam(mpc::boolParam("g2_16", "2 Grid 16", false));
    p.addParam(mpc::boolParam("g3_1", "3 Grid 1", false));
    p.addParam(mpc::boolParam("g3_2", "3 Grid 2", false));
    p.addParam(mpc::boolParam("g3_3", "3 Grid 3", false));
    p.addParam(mpc::boolParam("g3_4", "3 Grid 4", false));
    p.addParam(mpc::boolParam("g3_5", "3 Grid 5", false));
    p.addParam(mpc::boolParam("g3_6", "3 Grid 6", false));
    p.addParam(mpc::boolParam("g3_7", "3 Grid 7", false));
    p.addParam(mpc::boolParam("g3_8", "3 Grid 8", false));
    p.addParam(mpc::boolParam("g3_9", "3 Grid 9", false));
    p.addParam(mpc::boolParam("g3_10", "3 Grid 10", false));
    p.addParam(mpc::boolParam("g3_11", "3 Grid 11", false));
    p.addParam(mpc::boolParam("g3_12", "3 Grid 12", false));
    p.addParam(mpc::boolParam("g3_13", "3 Grid 13", false));
    p.addParam(mpc::boolParam("g3_14", "3 Grid 14", false));
    p.addParam(mpc::boolParam("g3_15", "3 Grid 15", false));
    p.addParam(mpc::boolParam("g3_16", "3 Grid 16", false));
    p.addParam(mpc::boolParam("g4_1", "4 Grid 1", false));
    p.addParam(mpc::boolParam("g4_2", "4 Grid 2", false));
    p.addParam(mpc::boolParam("g4_3", "4 Grid 3", false));
    p.addParam(mpc::boolParam("g4_4", "4 Grid 4", false));
    p.addParam(mpc::boolParam("g4_5", "4 Grid 5", false));
    p.addParam(mpc::boolParam("g4_6", "4 Grid 6", false));
    p.addParam(mpc::boolParam("g4_7", "4 Grid 7", false));
    p.addParam(mpc::boolParam("g4_8", "4 Grid 8", false));
    p.addParam(mpc::boolParam("g4_9", "4 Grid 9", false));
    p.addParam(mpc::boolParam("g4_10", "4 Grid 10", false));
    p.addParam(mpc::boolParam("g4_11", "4 Grid 11", false));
    p.addParam(mpc::boolParam("g4_12", "4 Grid 12", false));
    p.addParam(mpc::boolParam("g4_13", "4 Grid 13", false));
    p.addParam(mpc::boolParam("g4_14", "4 Grid 14", false));
    p.addParam(mpc::boolParam("g4_15", "4 Grid 15", false));
    p.addParam(mpc::boolParam("g4_16", "4 Grid 16", false));
    p.addParam(mpc::boolParam("g5_1", "5A Grid 1", false));
    p.addParam(mpc::boolParam("g5_2", "5A Grid 2", false));
    p.addParam(mpc::boolParam("g5_3", "5A Grid 3", false));
    p.addParam(mpc::boolParam("g5_4", "5A Grid 4", false));
    p.addParam(mpc::boolParam("g5_5", "5A Grid 5", false));
    p.addParam(mpc::boolParam("g5_6", "5A Grid 6", false));
    p.addParam(mpc::boolParam("g5_7", "5A Grid 7", false));
    p.addParam(mpc::boolParam("g5_8", "5A Grid 8", false));
    p.addParam(mpc::boolParam("g5_9", "5A Grid 9", false));
    p.addParam(mpc::boolParam("g5_10", "5A Grid 10", false));
    p.addParam(mpc::boolParam("g5_11", "5A Grid 11", false));
    p.addParam(mpc::boolParam("g5_12", "5A Grid 12", false));
    p.addParam(mpc::boolParam("g5_13", "5A Grid 13", false));
    p.addParam(mpc::boolParam("g5_14", "5A Grid 14", false));
    p.addParam(mpc::boolParam("g5_15", "5A Grid 15", false));
    p.addParam(mpc::boolParam("g5_16", "5A Grid 16", false));
    p.addParam(mpc::boolParam("g6_1", "5B Grid 1", false));
    p.addParam(mpc::boolParam("g6_2", "5B Grid 2", false));
    p.addParam(mpc::boolParam("g6_3", "5B Grid 3", false));
    p.addParam(mpc::boolParam("g6_4", "5B Grid 4", false));
    p.addParam(mpc::boolParam("g6_5", "5B Grid 5", false));
    p.addParam(mpc::boolParam("g6_6", "5B Grid 6", false));
    p.addParam(mpc::boolParam("g6_7", "5B Grid 7", false));
    p.addParam(mpc::boolParam("g6_8", "5B Grid 8", false));
    p.addParam(mpc::boolParam("g6_9", "5B Grid 9", false));
    p.addParam(mpc::boolParam("g6_10", "5B Grid 10", false));
    p.addParam(mpc::boolParam("g6_11", "5B Grid 11", false));
    p.addParam(mpc::boolParam("g6_12", "5B Grid 12", false));
    p.addParam(mpc::boolParam("g6_13", "5B Grid 13", false));
    p.addParam(mpc::boolParam("g6_14", "5B Grid 14", false));
    p.addParam(mpc::boolParam("g6_15", "5B Grid 15", false));
    p.addParam(mpc::boolParam("g6_16", "5B Grid 16", false));
    p.addParam(mpc::boolParam("g7_1", "6A Grid 1", false));
    p.addParam(mpc::boolParam("g7_2", "6A Grid 2", false));
    p.addParam(mpc::boolParam("g7_3", "6A Grid 3", false));
    p.addParam(mpc::boolParam("g7_4", "6A Grid 4", false));
    p.addParam(mpc::boolParam("g7_5", "6A Grid 5", false));
    p.addParam(mpc::boolParam("g7_6", "6A Grid 6", false));
    p.addParam(mpc::boolParam("g7_7", "6A Grid 7", false));
    p.addParam(mpc::boolParam("g7_8", "6A Grid 8", false));
    p.addParam(mpc::boolParam("g7_9", "6A Grid 9", false));
    p.addParam(mpc::boolParam("g7_10", "6A Grid 10", false));
    p.addParam(mpc::boolParam("g7_11", "6A Grid 11", false));
    p.addParam(mpc::boolParam("g7_12", "6A Grid 12", false));
    p.addParam(mpc::boolParam("g7_13", "6A Grid 13", false));
    p.addParam(mpc::boolParam("g7_14", "6A Grid 14", false));
    p.addParam(mpc::boolParam("g7_15", "6A Grid 15", false));
    p.addParam(mpc::boolParam("g7_16", "6A Grid 16", false));
    p.addParam(mpc::boolParam("g8_1", "6B Grid 1", false));
    p.addParam(mpc::boolParam("g8_2", "6B Grid 2", false));
    p.addParam(mpc::boolParam("g8_3", "6B Grid 3", false));
    p.addParam(mpc::boolParam("g8_4", "6B Grid 4", false));
    p.addParam(mpc::boolParam("g8_5", "6B Grid 5", false));
    p.addParam(mpc::boolParam("g8_6", "6B Grid 6", false));
    p.addParam(mpc::boolParam("g8_7", "6B Grid 7", false));
    p.addParam(mpc::boolParam("g8_8", "6B Grid 8", false));
    p.addParam(mpc::boolParam("g8_9", "6B Grid 9", false));
    p.addParam(mpc::boolParam("g8_10", "6B Grid 10", false));
    p.addParam(mpc::boolParam("g8_11", "6B Grid 11", false));
    p.addParam(mpc::boolParam("g8_12", "6B Grid 12", false));
    p.addParam(mpc::boolParam("g8_13", "6B Grid 13", false));
    p.addParam(mpc::boolParam("g8_14", "6B Grid 14", false));
    p.addParam(mpc::boolParam("g8_15", "6B Grid 15", false));
    p.addParam(mpc::boolParam("g8_16", "6B Grid 16", false));
    p.addParam(mpc::boolParam("g9_1", "S1 Grid 1", false));
    p.addParam(mpc::boolParam("g9_2", "S1 Grid 2", false));
    p.addParam(mpc::boolParam("g9_3", "S1 Grid 3", false));
    p.addParam(mpc::boolParam("g9_4", "S1 Grid 4", false));
    p.addParam(mpc::boolParam("g9_5", "S1 Grid 5", false));
    p.addParam(mpc::boolParam("g9_6", "S1 Grid 6", false));
    p.addParam(mpc::boolParam("g9_7", "S1 Grid 7", false));
    p.addParam(mpc::boolParam("g9_8", "S1 Grid 8", false));
    p.addParam(mpc::boolParam("g9_9", "S1 Grid 9", false));
    p.addParam(mpc::boolParam("g9_10", "S1 Grid 10", false));
    p.addParam(mpc::boolParam("g9_11", "S1 Grid 11", false));
    p.addParam(mpc::boolParam("g9_12", "S1 Grid 12", false));
    p.addParam(mpc::boolParam("g9_13", "S1 Grid 13", false));
    p.addParam(mpc::boolParam("g9_14", "S1 Grid 14", false));
    p.addParam(mpc::boolParam("g9_15", "S1 Grid 15", false));
    p.addParam(mpc::boolParam("g9_16", "S1 Grid 16", false));
    p.addParam(mpc::boolParam("g10_1", "S2 Grid 1", false));
    p.addParam(mpc::boolParam("g10_2", "S2 Grid 2", false));
    p.addParam(mpc::boolParam("g10_3", "S2 Grid 3", false));
    p.addParam(mpc::boolParam("g10_4", "S2 Grid 4", false));
    p.addParam(mpc::boolParam("g10_5", "S2 Grid 5", false));
    p.addParam(mpc::boolParam("g10_6", "S2 Grid 6", false));
    p.addParam(mpc::boolParam("g10_7", "S2 Grid 7", false));
    p.addParam(mpc::boolParam("g10_8", "S2 Grid 8", false));
    p.addParam(mpc::boolParam("g10_9", "S2 Grid 9", false));
    p.addParam(mpc::boolParam("g10_10", "S2 Grid 10", false));
    p.addParam(mpc::boolParam("g10_11", "S2 Grid 11", false));
    p.addParam(mpc::boolParam("g10_12", "S2 Grid 12", false));
    p.addParam(mpc::boolParam("g10_13", "S2 Grid 13", false));
    p.addParam(mpc::boolParam("g10_14", "S2 Grid 14", false));
    p.addParam(mpc::boolParam("g10_15", "S2 Grid 15", false));
    p.addParam(mpc::boolParam("g10_16", "S2 Grid 16", false));
    p.addParam(mpc::boolParam("g11_1", "DA Grid 1", false));
    p.addParam(mpc::boolParam("g11_2", "DA Grid 2", false));
    p.addParam(mpc::boolParam("g11_3", "DA Grid 3", false));
    p.addParam(mpc::boolParam("g11_4", "DA Grid 4", false));
    p.addParam(mpc::boolParam("g11_5", "DA Grid 5", false));
    p.addParam(mpc::boolParam("g11_6", "DA Grid 6", false));
    p.addParam(mpc::boolParam("g11_7", "DA Grid 7", false));
    p.addParam(mpc::boolParam("g11_8", "DA Grid 8", false));
    p.addParam(mpc::boolParam("g11_9", "DA Grid 9", false));
    p.addParam(mpc::boolParam("g11_10", "DA Grid 10", false));
    p.addParam(mpc::boolParam("g11_11", "DA Grid 11", false));
    p.addParam(mpc::boolParam("g11_12", "DA Grid 12", false));
    p.addParam(mpc::boolParam("g11_13", "DA Grid 13", false));
    p.addParam(mpc::boolParam("g11_14", "DA Grid 14", false));
    p.addParam(mpc::boolParam("g11_15", "DA Grid 15", false));
    p.addParam(mpc::boolParam("g11_16", "DA Grid 16", false));
    p.addParam(mpc::boolParam("g12_1", "SA Grid 1", false));
    p.addParam(mpc::boolParam("g12_2", "SA Grid 2", false));
    p.addParam(mpc::boolParam("g12_3", "SA Grid 3", false));
    p.addParam(mpc::boolParam("g12_4", "SA Grid 4", false));
    p.addParam(mpc::boolParam("g12_5", "SA Grid 5", false));
    p.addParam(mpc::boolParam("g12_6", "SA Grid 6", false));
    p.addParam(mpc::boolParam("g12_7", "SA Grid 7", false));
    p.addParam(mpc::boolParam("g12_8", "SA Grid 8", false));
    p.addParam(mpc::boolParam("g12_9", "SA Grid 9", false));
    p.addParam(mpc::boolParam("g12_10", "SA Grid 10", false));
    p.addParam(mpc::boolParam("g12_11", "SA Grid 11", false));
    p.addParam(mpc::boolParam("g12_12", "SA Grid 12", false));
    p.addParam(mpc::boolParam("g12_13", "SA Grid 13", false));
    p.addParam(mpc::boolParam("g12_14", "SA Grid 14", false));
    p.addParam(mpc::boolParam("g12_15", "SA Grid 15", false));
    p.addParam(mpc::boolParam("g12_16", "SA Grid 16", false));
    { auto q = mpc::intParam("d1", "Digit 1", 0, 42, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("d2", "Digit 2", 0, 42, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("d3", "Digit 3", 0, 42, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("info", "Read-out", 0, 999, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("peak", "Peak", 0, 1, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("beat", "Beat", 0, 1, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("bars", "Bar Lamps", 0, 24, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("wlamp", "Write Lamp", 0, 1, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("orig", "Original Value", 0, 1, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("wl", "Wave Name", 0, 999, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("wl2", "Wave Name 2", 0, 999, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("fxn", "Effect Name", 0, 10, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("ml", "Motion Lamps", 0, 2, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l1", "Lamp 1", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l2", "Lamp 2", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l3", "Lamp 3", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l4", "Lamp 4", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l5", "Lamp 5", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l6", "Lamp 6", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l7", "Lamp 7", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l8", "Lamp 8", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l9", "Lamp 9", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l10", "Lamp 10", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l11", "Lamp 11", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l12", "Lamp 12", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l13", "Lamp 13", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l14", "Lamp 14", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l15", "Lamp 15", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l16", "Lamp 16", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl1", "Part Lamp 1", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl2", "Part Lamp 2", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl3", "Part Lamp 3", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl4", "Part Lamp 4", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl5", "Part Lamp 5", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl6", "Part Lamp 6", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl7", "Part Lamp 7", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl8", "Part Lamp 8", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl9", "Part Lamp 9", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl10", "Part Lamp 10", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl11", "Part Lamp 11", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl12", "Part Lamp 12", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl13", "Part Lamp 13", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl14", "Part Lamp 14", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl15", "Part Lamp 15", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl16", "Part Lamp 16", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl1", "Song Lamp 1", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl2", "Song Lamp 2", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl3", "Song Lamp 3", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl4", "Song Lamp 4", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl5", "Song Lamp 5", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl6", "Song Lamp 6", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl7", "Song Lamp 7", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl8", "Song Lamp 8", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl9", "Song Lamp 9", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl10", "Song Lamp 10", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl11", "Song Lamp 11", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl12", "Song Lamp 12", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl13", "Song Lamp 13", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl14", "Song Lamp 14", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl15", "Song Lamp 15", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl16", "Song Lamp 16", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at1", "1 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at2", "2 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at3", "3 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at4", "4 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at5", "5A Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at6", "5B Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at7", "6A Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at8", "6B Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at9", "S1 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at10", "S2 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at11", "DA Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at12", "SA Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::choiceParam("learn", "Learn", {"Off", "Part 1", "Part 2", "Part 3", "Part 4", "Part 5A", "Part 5B", "Part 6A", "Part 6B", "Synth 1", "Synth 2", "Reset All"}, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad0", "Pad Part 1", 0, 128, 36); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad1", "Pad Part 2", 0, 128, 37); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad2", "Pad Part 3", 0, 128, 38); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad3", "Pad Part 4", 0, 128, 39); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad4", "Pad Part 5A", 0, 128, 40); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad5", "Pad Part 5B", 0, 128, 41); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad6", "Pad Part 6A", 0, 128, 42); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad7", "Pad Part 6B", 0, 128, 43); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad8", "Pad Synth 1", 0, 128, 44); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad9", "Pad Synth 2", 0, 128, 45); q.automatable = false; p.addParam(q); }
    p.addParam(mpc::intParam("bend", "Bend Range", 0, 12, 2));
}
}  // namespace tg
