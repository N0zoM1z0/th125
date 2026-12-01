#pragma once

// Camera quadrilateral helpers; inclusive comparisons follow the target.
int __stdcall PhotoPointInRectangle(float ax, float ay, float bx, float by,
                                   float cx, float cy, float px, float py);
int __stdcall PhotoSegmentsIntersect(float ax, float ay, float bx, float by,
                                    float cx, float cy, float dx, float dy);
