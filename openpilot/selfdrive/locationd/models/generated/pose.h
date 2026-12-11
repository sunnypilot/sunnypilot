#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4824481475817153653);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1286600035405986673);
void pose_H_mod_fun(double *state, double *out_6987434529857344309);
void pose_f_fun(double *state, double dt, double *out_4259310665075184561);
void pose_F_fun(double *state, double dt, double *out_3717264788004737814);
void pose_h_4(double *state, double *unused, double *out_4985735844559886693);
void pose_H_4(double *state, double *unused, double *out_8185087465061258054);
void pose_h_10(double *state, double *unused, double *out_7523717833555106396);
void pose_H_10(double *state, double *unused, double *out_8066585459968072282);
void pose_h_13(double *state, double *unused, double *out_8691195071729225502);
void pose_H_13(double *state, double *unused, double *out_7049382783315960761);
void pose_h_14(double *state, double *unused, double *out_5802405105710856921);
void pose_H_14(double *state, double *unused, double *out_6298415752308809033);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}