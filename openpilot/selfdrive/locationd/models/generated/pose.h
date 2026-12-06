#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6008957500595582936);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_994687947935217557);
void pose_H_mod_fun(double *state, double *out_4737228062803166302);
void pose_f_fun(double *state, double dt, double *out_3771096755902561288);
void pose_F_fun(double *state, double dt, double *out_6103855768401763583);
void pose_h_4(double *state, double *unused, double *out_4366579912402594294);
void pose_H_4(double *state, double *unused, double *out_8556997625867304579);
void pose_h_10(double *state, double *unused, double *out_8285853672239035672);
void pose_H_10(double *state, double *unused, double *out_4363831724920250698);
void pose_h_13(double *state, double *unused, double *out_1227232720009792573);
void pose_H_13(double *state, double *unused, double *out_5344723800534971778);
void pose_h_14(double *state, double *unused, double *out_2076837648421934210);
void pose_H_14(double *state, double *unused, double *out_4593756769527820050);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}