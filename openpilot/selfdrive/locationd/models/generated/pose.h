#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1628795330731185778);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7715075147037496725);
void pose_H_mod_fun(double *state, double *out_1329696338927962038);
void pose_f_fun(double *state, double dt, double *out_8951708599628450241);
void pose_F_fun(double *state, double dt, double *out_5452738059684803999);
void pose_h_4(double *state, double *unused, double *out_8005102939569877029);
void pose_H_4(double *state, double *unused, double *out_2527643820810860142);
void pose_h_10(double *state, double *unused, double *out_4849352402101458769);
void pose_H_10(double *state, double *unused, double *out_7649238202937381529);
void pose_h_13(double *state, double *unused, double *out_296622135066426403);
void pose_H_13(double *state, double *unused, double *out_5739917646143192943);
void pose_h_14(double *state, double *unused, double *out_4062246725477151967);
void pose_H_14(double *state, double *unused, double *out_6490884677150344671);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}