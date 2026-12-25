#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5160249134488244657);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_408294236146665941);
void pose_H_mod_fun(double *state, double *out_8273630845917296206);
void pose_f_fun(double *state, double dt, double *out_7735030434111857916);
void pose_F_fun(double *state, double dt, double *out_1827493253630797797);
void pose_h_4(double *state, double *unused, double *out_4601737194287886514);
void pose_H_4(double *state, double *unused, double *out_3659003808987979842);
void pose_h_10(double *state, double *unused, double *out_869866858605915295);
void pose_H_10(double *state, double *unused, double *out_2523355110017566642);
void pose_h_13(double *state, double *unused, double *out_7329458922404450758);
void pose_H_13(double *state, double *unused, double *out_3951627399328721087);
void pose_h_14(double *state, double *unused, double *out_4711977656316424919);
void pose_H_14(double *state, double *unused, double *out_304237047351504687);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}