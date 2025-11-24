#include "MP3Track.h"
#include <iostream>
#include <cmath>
#include <algorithm>

MP3Track::MP3Track(const std::string& title, const std::vector<std::string>& artists, 
                   int duration, int bpm, int bitrate, bool has_tags)
    : AudioTrack(title, artists, duration, bpm), bitrate(bitrate), has_id3_tags(has_tags) {

    std::cout << "MP3Track created: " << bitrate << " kbps" << std::endl;
}

// ========== TODO: STUDENTS IMPLEMENT THESE VIRTUAL FUNCTIONS ==========

void MP3Track::load() {
    std::cout << "[MP3Track::load] Loading MP3: \"" << title
              << "\" at " << bitrate << " kbps...\n";
    // TODO: Implement MP3 loading with format-specific operations
    // NOTE: Use exactly 2 spaces before the arrow (→) character
    if(has_id3_tags)
        cout << "  -> Processing ID3 metadata (artist info, album art, etc.)..."<< endl;
    else
        cout << "  -> No ID3 tags found"<< endl; 

    cout << "  → Decoding MP3 frames..." << endl;
    cout << "  → Load complete." << endl;
}

void MP3Track::analyze_beatgrid() {
     std::cout << "[MP3Track::analyze_beatgrid] Analyzing beat grid for: \"" << title << "\"\n";
    // TODO: Implement MP3-specific beat detection analysis
    // NOTE: Use exactly 2 spaces before each arrow (→) character
    double beats = (duration_seconds / 60.0) * bpm;
    double precision_factor = bitrate / 320.0;
    cout << "  Estimated beats: " << beats << "  -> Compression precision factor:  " << precision_factor << endl;
}

double MP3Track::get_quality_score() const {
    // TODO: Implement comprehensive quality scoring
    // NOTE: This method does NOT print anything
    double base_score = (((double)bitrate) / 320.0) * 100.0;
    if(has_id3_tags) base_score += 5.0;
    if(bitrate < 128) base_score -= 10.0;
    if(base_score > 100.0) base_score = 100.0;
    else if(base_score < 0.0) base_score = 0.0;
    return base_score; // Replace with your implementation
    
}

PointerWrapper<AudioTrack> MP3Track::clone() const {
    // TODO: Implement polymorphic cloning
    //AudioTrack* audio_track = new MP3Track(this); 
    AudioTrack* audio_track = new MP3Track(*this) ;
    return PointerWrapper<AudioTrack>(audio_track); // Replace with your implementation
}