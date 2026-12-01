#pragma once

// Note.java: a note's place on the staff (0 is the lowest line, counted in
// steps of half a line) and its length (1 is a whole note, 1/4 a quarter
// note).
struct Note {
    int note;
    double value;
};
