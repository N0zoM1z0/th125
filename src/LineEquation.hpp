#pragma once

// The first output is the intercept for ordinary lines and X for near-vertical ones.
int __fastcall GetLineEquation(float *intercept, float *slope,
    float ax, float ay, float bx, float by);
