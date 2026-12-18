#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3603141233841636008);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3287067590044294547);
void pose_H_mod_fun(double *state, double *out_1190112393283239584);
void pose_f_fun(double *state, double dt, double *out_9168494713704045021);
void pose_F_fun(double *state, double dt, double *out_1121224980192808438);
void pose_h_4(double *state, double *unused, double *out_8525161893391172423);
void pose_H_4(double *state, double *unused, double *out_7754249272774581758);
void pose_h_10(double *state, double *unused, double *out_510609263223879456);
void pose_H_10(double *state, double *unused, double *out_2605187161796240560);
void pose_h_13(double *state, double *unused, double *out_7123922515192424829);
void pose_H_13(double *state, double *unused, double *out_4541975447442248957);
void pose_h_14(double *state, double *unused, double *out_8334399274337482245);
void pose_H_14(double *state, double *unused, double *out_7609706368639597562);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}