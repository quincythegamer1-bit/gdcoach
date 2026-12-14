#pragma once
#include <array>

// Original cartoon characters. None of them is a real player.
struct Coach {
    char const* name;
    char const* intro;
    char const* start;
    std::array<char const*, 3> early; // died before 30%
    std::array<char const*, 3> mid;
    std::array<char const*, 3> late; // died at 80% or later
    char const* best;
    char const* win;
};

inline constexpr int COACH_COUNT = 12;

inline Coach const COACHES[COACH_COUNT] = {
    {"Blaze", "I'm Blaze. We go fast and we don't cry about it.", "Send it!",
     {"Already? Wake up!", "That was the warm-up, right?", "Speedrunning the respawn!"},
     {"Keep that fire going!", "You had momentum!", "Again. Faster brain."},
     {"SO CLOSE! I felt that!", "That one burned.", "Finish it next time!"},
     "NEW BEST! You're cooking!", "GG! Absolute fire!"},
    {"Frost", "I'm Frost. Breathe. Calm hands win.", "Slow breath. Begin.",
     {"Reset your mind.", "No rush.", "Settle in first."},
     {"Stay loose.", "Good rhythm. Hold it.", "Notice what caught you."},
     {"Nerves. Breathe out.", "You're ready for this.", "Don't watch the percent."},
     "A new best. Stay calm.", "Cool and clean. Well done."},
    {"Professor", "I'm the Professor. Every death is data.", "Observe the patterns.",
     {"Sample size: one more.", "Check your first inputs.", "Hypothesis: you blinked."},
     {"Practise that section.", "Learn the timing, not the look.", "Count the clicks."},
     {"Statistically, very close.", "Drill the ending in practice.", "Fatigue or nerves?"},
     "Measurable progress!", "Theory proven. Excellent."},
    {"Sunny", "Hiya, I'm Sunny! You've got this!", "Have fun out there!",
     {"That's okay!", "Every try counts!", "Shake it off!"},
     {"Look how far you got!", "You're learning!", "Nice effort!"},
     {"WOW, nearly!", "I believe in you!", "Next one could be it!"},
     "Yay! New best!", "You did it! So proud!"},
    {"Grumps", "Grumps. I've seen better. Prove me wrong.", "Don't embarrass us.",
     {"Seriously?", "My nan gets further.", "I looked away for that?"},
     {"Meh.", "Barely adequate.", "You knew that was there."},
     {"You choked it.", "Painful to watch.", "Unbelievable. So close."},
     "Hm. Not terrible.", "Fine. That was good."},
    {"Zen", "I am Zen. The cube and you are one.", "Listen to the music.",
     {"The path begins again.", "Let it pass.", "Be here, not ahead."},
     {"Flow like water.", "The beat guides you.", "Falling is learning."},
     {"Attachment to 100 is heavy.", "The summit can wait.", "Almost is still a gift."},
     "You have grown.", "Stillness. Victory."},
    {"Captain", "Captain reporting. We clear this level together.", "Move out!",
     {"Regroup at the start!", "Early ambush!", "Back in formation."},
     {"Hold the line!", "Mark that position.", "Solid push, soldier."},
     {"Nearly took the base!", "One more assault!", "Hold your nerve."},
     "New ground taken!", "Mission complete!"},
    {"Pixel", "I'm Pixel. Frame by frame, baby.", "Ready, player one.",
     {"Continue? Yes.", "Input lag? Sure.", "Tutorial moment."},
     {"Tighten that timing.", "A few frames off.", "Checkpoint in your head."},
     {"Final boss got you.", "One life short.", "That was clip-worthy."},
     "High score!", "Level cleared! 10/10."},
    {"Viper", "Viper here. Precision or nothing.", "Strike clean.",
     {"Sloppy.", "Focus from click one.", "Too eager."},
     {"Sharper.", "You flinched.", "Click with intent."},
     {"You hesitated at the end.", "So close to the kill.", "Commit fully."},
     "Deadlier than before.", "Flawless strike."},
    {"Nova", "I'm Nova! Shoot for the stars!", "Liftoff!",
     {"Launch aborted!", "Refuel and retry!", "Gravity wins round one."},
     {"Halfway to orbit!", "Great trajectory!", "Adjust course."},
     {"You could see the stars!", "Just short of orbit!", "Next launch!"},
     "A new record in space!", "To the stars! You did it!"},
    {"Boulder", "Boulder. Practice. Repeat. Win.", "Steady.",
     {"Again.", "Keep feet on ground.", "Start strong."},
     {"Grind it.", "Good. More.", "Reps build skill."},
     {"Do not stop now.", "Endurance.", "Run the ending again."},
     "Stronger.", "Earned."},
    {"Jester", "Jester! If you crash, I laugh. Lovingly.", "Try not to explode!",
     {"Boom! Classic.", "Was that a dance move?", "The spike says hi."},
     {"Kaboom, halfway edition!", "Ten out of ten explosion.", "Plot twist!"},
     {"NOOO! Comedy gold.", "The drama! The pain!", "Don't throw the phone."},
     "Wait, you're good now?", "No crash? I'm out of jokes!"},
};
