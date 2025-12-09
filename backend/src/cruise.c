#include "../include/cruise.h"
#include <math.h>
#include <stdio.h>

// ====================== GLOBAL STATE ===========================
double current_speed = 0;   // km/h
double target_speed  = 0;   // km/h
int cruise_on = 0;
int acc_on = 0;

double throttle = 0;        // 0..1
double rpm = 800;           // idle
int gear = 1;

// ====================== PHYSICS CONSTANTS =======================
static const double mass = 1400.0;     // vehicle mass (kg)
static const double Cd = 0.32;         // aerodynamic drag coefficient
static const double A = 2.20;          // frontal area (m2)
static const double rho = 1.225;       // air density
static const double Crr = 0.015;       // rolling resistance
static const double g = 9.81;          // gravity
static const double wheel_radius = 0.34; // meters

// Drivetrain
static const double gear_ratio_table[] = {0, 3.50, 2.10, 1.40, 1.00, 0.80};
static const int N_GEARS = 5;
static const double final_drive = 3.20;
static const double driveline_eff = 0.88;

// RPM limits
static const double idle_rpm = 800.0;
static const double redline = 7500.0;

// ACC lead vehicle simulation
double lead_car_speed = 50;       // km/h
double lead_car_distance = 45;    // meters


// ====================== TORQUE CURVE ============================
// Typical modern turbo engine (N·m)
static const int TORQUE_POINTS = 9;
static const double torque_rpm[] = {800, 1500, 2000, 2500, 3000, 4000, 5000, 6000, 7000};
static const double torque_nm[]  = {160, 300, 360, 400, 430, 420, 390, 340, 280};

// linear interpolation lookup
double engine_torque_map(double erpm)
{
    if (erpm <= torque_rpm[0]) {
        double frac = erpm / torque_rpm[0];
        if (frac < 0) frac = 0;
        return torque_nm[0] * frac;
    }

    if (erpm >= torque_rpm[TORQUE_POINTS-1]) {
        return torque_nm[TORQUE_POINTS-1];
    }

    for (int i = 0; i < TORQUE_POINTS - 1; i++) {
        if (erpm >= torque_rpm[i] && erpm <= torque_rpm[i+1]) {
            double t = (erpm - torque_rpm[i]) /
                       (torque_rpm[i+1] - torque_rpm[i]);
            return torque_nm[i] + t * (torque_nm[i+1] - torque_nm[i]);
        }
    }
    return torque_nm[TORQUE_POINTS-1];
}


// smoothing helper
static double smooth(double now, double target, double f)
{
    return now + (target - now) * f;
}


// ====================== CONTROL ACTIONS ===========================
void set_speed(double v)
{
    target_speed = v;
    cruise_on = 1;
}

void increase_speed()
{
    target_speed += 5;
    cruise_on = 1;
}

void decrease_speed()
{
    target_speed -= 5;
    cruise_on = 1;
}

void apply_brake()
{
    current_speed *= 0.60;
    throttle = 0;
    cruise_on = 0;
    acc_on = 0;
}

void toggle_acc()
{
    acc_on = !acc_on;
    if (acc_on) cruise_on = 1;
}


// ====================== MAIN PHYSICS LOOP ==========================
void update_physics()
{
    const double dt = 0.05;    // 20 Hz physics loop
    double v_mps = current_speed / 3.6;

    // ---------------- ACC LOGIC -----------------
    if (acc_on) {
        if (lead_car_distance < 25) {
            target_speed = lead_car_speed * 0.90;
        }

        // distance dynamics
        lead_car_distance += (lead_car_speed - current_speed) * dt;
    }

    // ---------------- SPEED CONTROLLER -----------
    double error = target_speed - current_speed;
    double throttle_cmd = error * 0.04;

    if (throttle_cmd < 0) throttle_cmd = 0;
    if (throttle_cmd > 1) throttle_cmd = 1;

    throttle = smooth(throttle, throttle_cmd, 0.15);

    // ---------------- RPM CALC -------------------
    double wheel_rpm = (v_mps / (2 * M_PI * wheel_radius)) * 60.0;
    double gear_ratio = gear_ratio_table[gear];
    double engine_rpm = wheel_rpm * gear_ratio * final_drive;

    if (engine_rpm < idle_rpm) engine_rpm = idle_rpm;
    if (engine_rpm > redline) engine_rpm = redline;

    rpm = engine_rpm;

    // ---------------- TORQUE & DRIVETRAIN ----------
    double base_torque = engine_torque_map(engine_rpm);
    double engine_torque = base_torque * throttle;

    double wheel_torque = engine_torque * gear_ratio * final_drive * driveline_eff;
    double F_drive = wheel_torque / wheel_radius;

    // ---------------- FORCES -----------------------
    double F_drag = 0.5 * rho * Cd * A * v_mps * v_mps;
    double F_roll = Crr * mass * g;

    double F_net = F_drive - (F_drag + F_roll);
    double accel = F_net / mass;

    v_mps += accel * dt;
    if (v_mps < 0) v_mps = 0;

    current_speed = v_mps * 3.6;

    // ---------------- GEAR SELECTION ----------------
    if (current_speed < 10) gear = 1;
    else if (current_speed < 30) gear = 2;
    else if (current_speed < 60) gear = 3;
    else if (current_speed < 90) gear = 4;
    else gear = 5;
}
