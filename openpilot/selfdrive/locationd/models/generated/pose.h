#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7394057566307680904);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1250221519122191413);
void pose_H_mod_fun(double *state, double *out_1893975701834520563);
void pose_f_fun(double *state, double dt, double *out_891829569218287063);
void pose_F_fun(double *state, double dt, double *out_5620913704230134522);
void pose_h_4(double *state, double *unused, double *out_3600328339184617472);
void pose_H_4(double *state, double *unused, double *out_7050385964223300779);
void pose_h_10(double *state, double *unused, double *out_3119117425062863358);
void pose_H_10(double *state, double *unused, double *out_99955993797271155);
void pose_h_13(double *state, double *unused, double *out_6728321648163015303);
void pose_H_13(double *state, double *unused, double *out_3838112138890967978);
void pose_h_14(double *state, double *unused, double *out_5220023068886232191);
void pose_H_14(double *state, double *unused, double *out_8313569677190878541);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}