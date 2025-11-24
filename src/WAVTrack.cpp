#include "WAVTrack.h"
#include <iostream>

WAVTrack::WAVTrack(const std::string& title, const std::vector<std::string>& artists, 
                   int duration, int bpm, int sample_rate, int bit_depth)
    : AudioTrack(title, artists, duration, bpm), sample_rate(sample_rate), bit_depth(bit_depth) {

    std::cout << "WAVTrack created: " << sample_rate << "Hz/" << bit_depth << "bit" << std::endl;
}

// ========== TODO: STUDENTS IMPLEMENT THESE VIRTUAL FUNCTIONS ==========

void WAVTrack::load() {
    // TODO: Implement realistic WAV loading simulation
    // NOTE: Use exactly 2 spaces before the arrow (→) character
    cout << "[WAVTrack::load] Loading WAV: " << title << " at " << sample_rate << "Hz/<bit_depth>bit (uncompressed)...";
    long long size = duration_seconds * sample_rate * (bit_depth / 8) * 2;
    cout << "  -> Estimated file size: " << size << " bytes";
    cout << "  → Fast loading due to uncompressed format.";
}

void WAVTrack::analyze_beatgrid() {
    std::cout << "[WAVTrack::analyze_beatgrid] Analyzing beat grid for: \"" << title << "\"\n";
    // TODO: Implement WAV-specific beat detection analysis

    double beats = (duration_seconds / 60.0) * bpm;
    cout << "  Estimated beats: " << beats << "  -> Compression precision factor: 1 (uncompressed audio)";
}

double WAVTrack::get_quality_score() const {
    double base_score = 70.0;
    if(sample_rate >=44100) base_score += 10;
    if(sample_rate >= 96000) base_score += 5;
    if(bit_depth >= 16) base_score += 10;
    if(bit_depth>= 24) base_score += 5;
    if (base_score > 100.0) base_score = 100;
    return base_score; 
}

PointerWrapper<AudioTrack> WAVTrack::clone() const {
    // TODO: Implement the clone method
    return PointerWrapper<AudioTrack>(nullptr); // Replace with your implementation
}