#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6572232961188805593);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6961644705660497760);
void pose_H_mod_fun(double *state, double *out_8239720543617185327);
void pose_f_fun(double *state, double dt, double *out_8390985338154259917);
void pose_F_fun(double *state, double dt, double *out_7387437751818787138);
void pose_h_4(double *state, double *unused, double *out_7944696164480074886);
void pose_H_4(double *state, double *unused, double *out_5054505145053285554);
void pose_h_10(double *state, double *unused, double *out_8025046928071622883);
void pose_H_10(double *state, double *unused, double *out_9058108717390451923);
void pose_h_13(double *state, double *unused, double *out_5570002305261589877);
void pose_H_13(double *state, double *unused, double *out_8888260608355809578);
void pose_h_14(double *state, double *unused, double *out_5496319211132217100);
void pose_H_14(double *state, double *unused, double *out_8137293577348657850);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}