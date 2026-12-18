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
void car_err_fun(double *nom_x, double *delta_x, double *out_7744637332522295148);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4494041687391884129);
void car_H_mod_fun(double *state, double *out_2534438335499198948);
void car_f_fun(double *state, double dt, double *out_6046503444434089148);
void car_F_fun(double *state, double dt, double *out_7689423767028455802);
void car_h_25(double *state, double *unused, double *out_1454404769073361716);
void car_H_25(double *state, double *unused, double *out_7990967705236492863);
void car_h_24(double *state, double *unused, double *out_6162550029991064352);
void car_H_24(double *state, double *unused, double *out_4433042106434169727);
void car_h_30(double *state, double *unused, double *out_5091854297327384066);
void car_H_30(double *state, double *unused, double *out_5928080038345450555);
void car_h_26(double *state, double *unused, double *out_3625982622541308260);
void car_H_26(double *state, double *unused, double *out_6714273049599002529);
void car_h_27(double *state, double *unused, double *out_286660967997219979);
void car_H_27(double *state, double *unused, double *out_3753316726545025644);
void car_h_29(double *state, double *unused, double *out_8353216508721321905);
void car_H_29(double *state, double *unused, double *out_6438311382659842739);
void car_h_28(double *state, double *unused, double *out_2525891135272633404);
void car_H_28(double *state, double *unused, double *out_1355912365590312165);
void car_h_31(double *state, double *unused, double *out_1179210706788855827);
void car_H_31(double *state, double *unused, double *out_6088064947365651053);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}