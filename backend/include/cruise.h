#ifndef CRUISE_H
#define CRUISE_H

// ================= GLOBAL STATE =================

// vehicle dynamics
extern double current_speed;   // km/h
extern double target_speed;    // km/h

// engine + transmission
extern double throttle;        // 0..1
extern double rpm;             // engine RPM
extern int gear;               // 1..5

// control flags
extern int cruise_on;          // 0 = off, 1 = on
extern int acc_on;             // adaptive cruise control


// ================= CRUISE CONTROL API =================

// set cruise target speed
void set_speed(double v);

// increase target speed by +5
void increase_speed();

// decrease target speed by -5
void decrease_speed();

// apply brake (hard brake)
void apply_brake();

// toggle Adaptive Cruise Control (ACC)
void toggle_acc();


// ================= PHYSICS ENGINE =================

// Update all physics, engine, rpm, torque, gear selection.
// Called every 50ms from server.c
void update_physics();


#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
