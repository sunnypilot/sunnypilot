#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_950811045176085071);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8124414794224248656);
void pose_H_mod_fun(double *state, double *out_5091192774421596936);
void pose_f_fun(double *state, double dt, double *out_689295325467725276);
void pose_F_fun(double *state, double dt, double *out_568098559991050065);
void pose_h_4(double *state, double *unused, double *out_1793178502310491541);
void pose_H_4(double *state, double *unused, double *out_7507469492535995959);
void pose_h_10(double *state, double *unused, double *out_8626208071814118839);
void pose_H_10(double *state, double *unused, double *out_6762933614441502892);
void pose_h_13(double *state, double *unused, double *out_7916241417105448636);
void pose_H_13(double *state, double *unused, double *out_7727000755841222856);
void pose_h_14(double *state, double *unused, double *out_2979945660090579822);
void pose_H_14(double *state, double *unused, double *out_6976033724834071128);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}