#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4769324933650846722);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3486934543231984208);
void pose_H_mod_fun(double *state, double *out_9078598324357717598);
void pose_f_fun(double *state, double dt, double *out_2503231771119631788);
void pose_F_fun(double *state, double dt, double *out_8061327518196499361);
void pose_h_4(double *state, double *unused, double *out_324652258673761326);
void pose_H_4(double *state, double *unused, double *out_2150075644666996792);
void pose_h_10(double *state, double *unused, double *out_6398256626351405119);
void pose_H_10(double *state, double *unused, double *out_4069426687141990589);
void pose_h_13(double *state, double *unused, double *out_5162889861477183877);
void pose_H_13(double *state, double *unused, double *out_1062198180665336009);
void pose_h_14(double *state, double *unused, double *out_1343468255706959204);
void pose_H_14(double *state, double *unused, double *out_5232864076962369088);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}