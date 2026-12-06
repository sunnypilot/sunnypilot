#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_6520270524238564409);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2758862766558849404);
void car_H_mod_fun(double *state, double *out_5296862896546188965);
void car_f_fun(double *state, double dt, double *out_7575844436998076864);
void car_F_fun(double *state, double dt, double *out_3130940196321989432);
void car_h_25(double *state, double *unused, double *out_5475261038183761856);
void car_H_25(double *state, double *unused, double *out_1811795600487211115);
void car_h_24(double *state, double *unused, double *out_1167918916743986223);
void car_H_24(double *state, double *unused, double *out_4037503384466079677);
void car_h_30(double *state, double *unused, double *out_9112710566437784206);
void car_H_30(double *state, double *unused, double *out_8728485941978827870);
void car_h_26(double *state, double *unused, double *out_7440902935203948705);
void car_H_26(double *state, double *unused, double *out_1929707718386845109);
void car_h_27(double *state, double *unused, double *out_4307517237107620119);
void car_H_27(double *state, double *unused, double *out_6553722630178402959);
void car_h_29(double *state, double *unused, double *out_2713669049023935060);
void car_H_29(double *state, double *unused, double *out_9208026787416331562);
void car_h_28(double *state, double *unused, double *out_2903392249146601392);
void car_H_28(double *state, double *unused, double *out_242039113760678648);
void car_h_31(double *state, double *unused, double *out_1037265209392646092);
void car_H_31(double *state, double *unused, double *out_1842441562364171543);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}