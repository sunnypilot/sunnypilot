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
void car_err_fun(double *nom_x, double *delta_x, double *out_658105326616655268);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1016196188920931837);
void car_H_mod_fun(double *state, double *out_7371281042771947016);
void car_f_fun(double *state, double dt, double *out_5044547007238209339);
void car_F_fun(double *state, double dt, double *out_2183775166162654299);
void car_h_25(double *state, double *unused, double *out_7929564794450833924);
void car_H_25(double *state, double *unused, double *out_550056990201912789);
void car_h_24(double *state, double *unused, double *out_7814745228979759856);
void car_H_24(double *state, double *unused, double *out_4107982589004235925);
void car_h_30(double *state, double *unused, double *out_8755216900238676780);
void car_H_30(double *state, double *unused, double *out_3977639339925695409);
void car_h_26(double *state, double *unused, double *out_4689853905810029191);
void car_H_26(double *state, double *unused, double *out_3191446328672143435);
void car_h_27(double *state, double *unused, double *out_2927891526789988279);
void car_H_27(double *state, double *unused, double *out_6152402651726120320);
void car_h_29(double *state, double *unused, double *out_709558001464034071);
void car_H_29(double *state, double *unused, double *out_3467407995611303225);
void car_h_28(double *state, double *unused, double *out_2073781740870857366);
void car_H_28(double *state, double *unused, double *out_8549807012680833799);
void car_h_31(double *state, double *unused, double *out_6655495802830216040);
void car_H_31(double *state, double *unused, double *out_3817654430905494911);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}