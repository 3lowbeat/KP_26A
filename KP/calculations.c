
#include "calculations.h"
double calculate_q(double x) {
    if (x < 30.0)
        return 1.2 * x + 5.0;
    if (x < 60.0)
        return 0.9 * x + 14.0;
    return 0.5 * x + 38.0;
}
void control_init(ControlState* ctrl) {
    ctrl->prev_q = 0.0;
    ctrl->has_prev = 0;
    ctrl->chain = 0;
    ctrl->found = 0;
    ctrl->found_index = 0;
}

MeasurementState control_update(ControlState* ctrl, double q, Settings settings, int index) {
    if (q > settings.q0) {
        if (ctrl->has_prev && ctrl->prev_q > settings.q0 && q > ctrl->prev_q)
            ctrl->chain++;
        else
            ctrl->chain = 1;
    } else {
        ctrl->chain = 0;
    }

    if (!ctrl->found && ctrl->chain >= 3) {
        ctrl->found = 1;
        ctrl->found_index = index;
    }

    ctrl->prev_q = q;
    ctrl->has_prev = 1;

    return ctrl->found ? ALARM : NORMAL;
}
