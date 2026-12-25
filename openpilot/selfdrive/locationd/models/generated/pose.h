#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5621474113667630645);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8376420800544839030);
void pose_H_mod_fun(double *state, double *out_292194850186631956);
void pose_f_fun(double *state, double dt, double *out_2327831408431343154);
void pose_F_fun(double *state, double dt, double *out_2902314189160867415);
void pose_h_4(double *state, double *unused, double *out_2220733665087531115);
void pose_H_4(double *state, double *unused, double *out_8652166815871189386);
void pose_h_10(double *state, double *unused, double *out_2278973249649808307);
void pose_H_10(double *state, double *unused, double *out_3973756178603066474);
void pose_h_13(double *state, double *unused, double *out_1388314889092538134);
void pose_H_13(double *state, double *unused, double *out_5439892990538856585);
void pose_h_14(double *state, double *unused, double *out_2662480544770330541);
void pose_H_14(double *state, double *unused, double *out_4688925959531704857);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}