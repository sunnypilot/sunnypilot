#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5397279357325005956);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5933937720863326835);
void pose_H_mod_fun(double *state, double *out_7673743991007803357);
void pose_f_fun(double *state, double dt, double *out_5890605046819702007);
void pose_F_fun(double *state, double dt, double *out_4636317617642519286);
void pose_h_4(double *state, double *unused, double *out_6675389667235001526);
void pose_H_4(double *state, double *unused, double *out_1825662184255844636);
void pose_h_10(double *state, double *unused, double *out_7304475285605079835);
void pose_H_10(double *state, double *unused, double *out_7360325210842106364);
void pose_h_13(double *state, double *unused, double *out_8080300692419488060);
void pose_H_13(double *state, double *unused, double *out_5037936009588177437);
void pose_h_14(double *state, double *unused, double *out_7316570835880231109);
void pose_H_14(double *state, double *unused, double *out_5788903040595329165);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}