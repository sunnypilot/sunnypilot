#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1413992366957130493);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6021798224057677839);
void pose_H_mod_fun(double *state, double *out_8722251082353876409);
void pose_f_fun(double *state, double dt, double *out_4714163458549476161);
void pose_F_fun(double *state, double dt, double *out_6876357435450943996);
void pose_h_4(double *state, double *unused, double *out_2664847847564918002);
void pose_H_4(double *state, double *unused, double *out_2874169275601917688);
void pose_h_10(double *state, double *unused, double *out_4567694241757021524);
void pose_H_10(double *state, double *unused, double *out_8769282670887012408);
void pose_h_13(double *state, double *unused, double *out_8407407787841150071);
void pose_H_13(double *state, double *unused, double *out_6086443100934250489);
void pose_h_14(double *state, double *unused, double *out_6822344208160267208);
void pose_H_14(double *state, double *unused, double *out_6837410131941402217);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}