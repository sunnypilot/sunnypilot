#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_658105326616655268) {
   out_658105326616655268[0] = delta_x[0] + nom_x[0];
   out_658105326616655268[1] = delta_x[1] + nom_x[1];
   out_658105326616655268[2] = delta_x[2] + nom_x[2];
   out_658105326616655268[3] = delta_x[3] + nom_x[3];
   out_658105326616655268[4] = delta_x[4] + nom_x[4];
   out_658105326616655268[5] = delta_x[5] + nom_x[5];
   out_658105326616655268[6] = delta_x[6] + nom_x[6];
   out_658105326616655268[7] = delta_x[7] + nom_x[7];
   out_658105326616655268[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1016196188920931837) {
   out_1016196188920931837[0] = -nom_x[0] + true_x[0];
   out_1016196188920931837[1] = -nom_x[1] + true_x[1];
   out_1016196188920931837[2] = -nom_x[2] + true_x[2];
   out_1016196188920931837[3] = -nom_x[3] + true_x[3];
   out_1016196188920931837[4] = -nom_x[4] + true_x[4];
   out_1016196188920931837[5] = -nom_x[5] + true_x[5];
   out_1016196188920931837[6] = -nom_x[6] + true_x[6];
   out_1016196188920931837[7] = -nom_x[7] + true_x[7];
   out_1016196188920931837[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7371281042771947016) {
   out_7371281042771947016[0] = 1.0;
   out_7371281042771947016[1] = 0.0;
   out_7371281042771947016[2] = 0.0;
   out_7371281042771947016[3] = 0.0;
   out_7371281042771947016[4] = 0.0;
   out_7371281042771947016[5] = 0.0;
   out_7371281042771947016[6] = 0.0;
   out_7371281042771947016[7] = 0.0;
   out_7371281042771947016[8] = 0.0;
   out_7371281042771947016[9] = 0.0;
   out_7371281042771947016[10] = 1.0;
   out_7371281042771947016[11] = 0.0;
   out_7371281042771947016[12] = 0.0;
   out_7371281042771947016[13] = 0.0;
   out_7371281042771947016[14] = 0.0;
   out_7371281042771947016[15] = 0.0;
   out_7371281042771947016[16] = 0.0;
   out_7371281042771947016[17] = 0.0;
   out_7371281042771947016[18] = 0.0;
   out_7371281042771947016[19] = 0.0;
   out_7371281042771947016[20] = 1.0;
   out_7371281042771947016[21] = 0.0;
   out_7371281042771947016[22] = 0.0;
   out_7371281042771947016[23] = 0.0;
   out_7371281042771947016[24] = 0.0;
   out_7371281042771947016[25] = 0.0;
   out_7371281042771947016[26] = 0.0;
   out_7371281042771947016[27] = 0.0;
   out_7371281042771947016[28] = 0.0;
   out_7371281042771947016[29] = 0.0;
   out_7371281042771947016[30] = 1.0;
   out_7371281042771947016[31] = 0.0;
   out_7371281042771947016[32] = 0.0;
   out_7371281042771947016[33] = 0.0;
   out_7371281042771947016[34] = 0.0;
   out_7371281042771947016[35] = 0.0;
   out_7371281042771947016[36] = 0.0;
   out_7371281042771947016[37] = 0.0;
   out_7371281042771947016[38] = 0.0;
   out_7371281042771947016[39] = 0.0;
   out_7371281042771947016[40] = 1.0;
   out_7371281042771947016[41] = 0.0;
   out_7371281042771947016[42] = 0.0;
   out_7371281042771947016[43] = 0.0;
   out_7371281042771947016[44] = 0.0;
   out_7371281042771947016[45] = 0.0;
   out_7371281042771947016[46] = 0.0;
   out_7371281042771947016[47] = 0.0;
   out_7371281042771947016[48] = 0.0;
   out_7371281042771947016[49] = 0.0;
   out_7371281042771947016[50] = 1.0;
   out_7371281042771947016[51] = 0.0;
   out_7371281042771947016[52] = 0.0;
   out_7371281042771947016[53] = 0.0;
   out_7371281042771947016[54] = 0.0;
   out_7371281042771947016[55] = 0.0;
   out_7371281042771947016[56] = 0.0;
   out_7371281042771947016[57] = 0.0;
   out_7371281042771947016[58] = 0.0;
   out_7371281042771947016[59] = 0.0;
   out_7371281042771947016[60] = 1.0;
   out_7371281042771947016[61] = 0.0;
   out_7371281042771947016[62] = 0.0;
   out_7371281042771947016[63] = 0.0;
   out_7371281042771947016[64] = 0.0;
   out_7371281042771947016[65] = 0.0;
   out_7371281042771947016[66] = 0.0;
   out_7371281042771947016[67] = 0.0;
   out_7371281042771947016[68] = 0.0;
   out_7371281042771947016[69] = 0.0;
   out_7371281042771947016[70] = 1.0;
   out_7371281042771947016[71] = 0.0;
   out_7371281042771947016[72] = 0.0;
   out_7371281042771947016[73] = 0.0;
   out_7371281042771947016[74] = 0.0;
   out_7371281042771947016[75] = 0.0;
   out_7371281042771947016[76] = 0.0;
   out_7371281042771947016[77] = 0.0;
   out_7371281042771947016[78] = 0.0;
   out_7371281042771947016[79] = 0.0;
   out_7371281042771947016[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_5044547007238209339) {
   out_5044547007238209339[0] = state[0];
   out_5044547007238209339[1] = state[1];
   out_5044547007238209339[2] = state[2];
   out_5044547007238209339[3] = state[3];
   out_5044547007238209339[4] = state[4];
   out_5044547007238209339[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_5044547007238209339[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_5044547007238209339[7] = state[7];
   out_5044547007238209339[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2183775166162654299) {
   out_2183775166162654299[0] = 1;
   out_2183775166162654299[1] = 0;
   out_2183775166162654299[2] = 0;
   out_2183775166162654299[3] = 0;
   out_2183775166162654299[4] = 0;
   out_2183775166162654299[5] = 0;
   out_2183775166162654299[6] = 0;
   out_2183775166162654299[7] = 0;
   out_2183775166162654299[8] = 0;
   out_2183775166162654299[9] = 0;
   out_2183775166162654299[10] = 1;
   out_2183775166162654299[11] = 0;
   out_2183775166162654299[12] = 0;
   out_2183775166162654299[13] = 0;
   out_2183775166162654299[14] = 0;
   out_2183775166162654299[15] = 0;
   out_2183775166162654299[16] = 0;
   out_2183775166162654299[17] = 0;
   out_2183775166162654299[18] = 0;
   out_2183775166162654299[19] = 0;
   out_2183775166162654299[20] = 1;
   out_2183775166162654299[21] = 0;
   out_2183775166162654299[22] = 0;
   out_2183775166162654299[23] = 0;
   out_2183775166162654299[24] = 0;
   out_2183775166162654299[25] = 0;
   out_2183775166162654299[26] = 0;
   out_2183775166162654299[27] = 0;
   out_2183775166162654299[28] = 0;
   out_2183775166162654299[29] = 0;
   out_2183775166162654299[30] = 1;
   out_2183775166162654299[31] = 0;
   out_2183775166162654299[32] = 0;
   out_2183775166162654299[33] = 0;
   out_2183775166162654299[34] = 0;
   out_2183775166162654299[35] = 0;
   out_2183775166162654299[36] = 0;
   out_2183775166162654299[37] = 0;
   out_2183775166162654299[38] = 0;
   out_2183775166162654299[39] = 0;
   out_2183775166162654299[40] = 1;
   out_2183775166162654299[41] = 0;
   out_2183775166162654299[42] = 0;
   out_2183775166162654299[43] = 0;
   out_2183775166162654299[44] = 0;
   out_2183775166162654299[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2183775166162654299[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2183775166162654299[47] = -dt*stiffness_front*state[0]/state[1];
   out_2183775166162654299[48] = -dt*stiffness_front*state[0]/state[1];
   out_2183775166162654299[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2183775166162654299[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2183775166162654299[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2183775166162654299[52] = dt*stiffness_front*state[0]/state[1];
   out_2183775166162654299[53] = -9.8100000000000005*dt;
   out_2183775166162654299[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2183775166162654299[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2183775166162654299[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2183775166162654299[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2183775166162654299[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2183775166162654299[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2183775166162654299[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2183775166162654299[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2183775166162654299[62] = 0;
   out_2183775166162654299[63] = 0;
   out_2183775166162654299[64] = 0;
   out_2183775166162654299[65] = 0;
   out_2183775166162654299[66] = 0;
   out_2183775166162654299[67] = 0;
   out_2183775166162654299[68] = 0;
   out_2183775166162654299[69] = 0;
   out_2183775166162654299[70] = 1;
   out_2183775166162654299[71] = 0;
   out_2183775166162654299[72] = 0;
   out_2183775166162654299[73] = 0;
   out_2183775166162654299[74] = 0;
   out_2183775166162654299[75] = 0;
   out_2183775166162654299[76] = 0;
   out_2183775166162654299[77] = 0;
   out_2183775166162654299[78] = 0;
   out_2183775166162654299[79] = 0;
   out_2183775166162654299[80] = 1;
}
void h_25(double *state, double *unused, double *out_7929564794450833924) {
   out_7929564794450833924[0] = state[6];
}
void H_25(double *state, double *unused, double *out_550056990201912789) {
   out_550056990201912789[0] = 0;
   out_550056990201912789[1] = 0;
   out_550056990201912789[2] = 0;
   out_550056990201912789[3] = 0;
   out_550056990201912789[4] = 0;
   out_550056990201912789[5] = 0;
   out_550056990201912789[6] = 1;
   out_550056990201912789[7] = 0;
   out_550056990201912789[8] = 0;
}
void h_24(double *state, double *unused, double *out_7814745228979759856) {
   out_7814745228979759856[0] = state[4];
   out_7814745228979759856[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4107982589004235925) {
   out_4107982589004235925[0] = 0;
   out_4107982589004235925[1] = 0;
   out_4107982589004235925[2] = 0;
   out_4107982589004235925[3] = 0;
   out_4107982589004235925[4] = 1;
   out_4107982589004235925[5] = 0;
   out_4107982589004235925[6] = 0;
   out_4107982589004235925[7] = 0;
   out_4107982589004235925[8] = 0;
   out_4107982589004235925[9] = 0;
   out_4107982589004235925[10] = 0;
   out_4107982589004235925[11] = 0;
   out_4107982589004235925[12] = 0;
   out_4107982589004235925[13] = 0;
   out_4107982589004235925[14] = 1;
   out_4107982589004235925[15] = 0;
   out_4107982589004235925[16] = 0;
   out_4107982589004235925[17] = 0;
}
void h_30(double *state, double *unused, double *out_8755216900238676780) {
   out_8755216900238676780[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3977639339925695409) {
   out_3977639339925695409[0] = 0;
   out_3977639339925695409[1] = 0;
   out_3977639339925695409[2] = 0;
   out_3977639339925695409[3] = 0;
   out_3977639339925695409[4] = 1;
   out_3977639339925695409[5] = 0;
   out_3977639339925695409[6] = 0;
   out_3977639339925695409[7] = 0;
   out_3977639339925695409[8] = 0;
}
void h_26(double *state, double *unused, double *out_4689853905810029191) {
   out_4689853905810029191[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3191446328672143435) {
   out_3191446328672143435[0] = 0;
   out_3191446328672143435[1] = 0;
   out_3191446328672143435[2] = 0;
   out_3191446328672143435[3] = 0;
   out_3191446328672143435[4] = 0;
   out_3191446328672143435[5] = 0;
   out_3191446328672143435[6] = 0;
   out_3191446328672143435[7] = 1;
   out_3191446328672143435[8] = 0;
}
void h_27(double *state, double *unused, double *out_2927891526789988279) {
   out_2927891526789988279[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6152402651726120320) {
   out_6152402651726120320[0] = 0;
   out_6152402651726120320[1] = 0;
   out_6152402651726120320[2] = 0;
   out_6152402651726120320[3] = 1;
   out_6152402651726120320[4] = 0;
   out_6152402651726120320[5] = 0;
   out_6152402651726120320[6] = 0;
   out_6152402651726120320[7] = 0;
   out_6152402651726120320[8] = 0;
}
void h_29(double *state, double *unused, double *out_709558001464034071) {
   out_709558001464034071[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3467407995611303225) {
   out_3467407995611303225[0] = 0;
   out_3467407995611303225[1] = 1;
   out_3467407995611303225[2] = 0;
   out_3467407995611303225[3] = 0;
   out_3467407995611303225[4] = 0;
   out_3467407995611303225[5] = 0;
   out_3467407995611303225[6] = 0;
   out_3467407995611303225[7] = 0;
   out_3467407995611303225[8] = 0;
}
void h_28(double *state, double *unused, double *out_2073781740870857366) {
   out_2073781740870857366[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8549807012680833799) {
   out_8549807012680833799[0] = 1;
   out_8549807012680833799[1] = 0;
   out_8549807012680833799[2] = 0;
   out_8549807012680833799[3] = 0;
   out_8549807012680833799[4] = 0;
   out_8549807012680833799[5] = 0;
   out_8549807012680833799[6] = 0;
   out_8549807012680833799[7] = 0;
   out_8549807012680833799[8] = 0;
}
void h_31(double *state, double *unused, double *out_6655495802830216040) {
   out_6655495802830216040[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3817654430905494911) {
   out_3817654430905494911[0] = 0;
   out_3817654430905494911[1] = 0;
   out_3817654430905494911[2] = 0;
   out_3817654430905494911[3] = 0;
   out_3817654430905494911[4] = 0;
   out_3817654430905494911[5] = 0;
   out_3817654430905494911[6] = 0;
   out_3817654430905494911[7] = 0;
   out_3817654430905494911[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_658105326616655268) {
  err_fun(nom_x, delta_x, out_658105326616655268);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1016196188920931837) {
  inv_err_fun(nom_x, true_x, out_1016196188920931837);
}
void car_H_mod_fun(double *state, double *out_7371281042771947016) {
  H_mod_fun(state, out_7371281042771947016);
}
void car_f_fun(double *state, double dt, double *out_5044547007238209339) {
  f_fun(state,  dt, out_5044547007238209339);
}
void car_F_fun(double *state, double dt, double *out_2183775166162654299) {
  F_fun(state,  dt, out_2183775166162654299);
}
void car_h_25(double *state, double *unused, double *out_7929564794450833924) {
  h_25(state, unused, out_7929564794450833924);
}
void car_H_25(double *state, double *unused, double *out_550056990201912789) {
  H_25(state, unused, out_550056990201912789);
}
void car_h_24(double *state, double *unused, double *out_7814745228979759856) {
  h_24(state, unused, out_7814745228979759856);
}
void car_H_24(double *state, double *unused, double *out_4107982589004235925) {
  H_24(state, unused, out_4107982589004235925);
}
void car_h_30(double *state, double *unused, double *out_8755216900238676780) {
  h_30(state, unused, out_8755216900238676780);
}
void car_H_30(double *state, double *unused, double *out_3977639339925695409) {
  H_30(state, unused, out_3977639339925695409);
}
void car_h_26(double *state, double *unused, double *out_4689853905810029191) {
  h_26(state, unused, out_4689853905810029191);
}
void car_H_26(double *state, double *unused, double *out_3191446328672143435) {
  H_26(state, unused, out_3191446328672143435);
}
void car_h_27(double *state, double *unused, double *out_2927891526789988279) {
  h_27(state, unused, out_2927891526789988279);
}
void car_H_27(double *state, double *unused, double *out_6152402651726120320) {
  H_27(state, unused, out_6152402651726120320);
}
void car_h_29(double *state, double *unused, double *out_709558001464034071) {
  h_29(state, unused, out_709558001464034071);
}
void car_H_29(double *state, double *unused, double *out_3467407995611303225) {
  H_29(state, unused, out_3467407995611303225);
}
void car_h_28(double *state, double *unused, double *out_2073781740870857366) {
  h_28(state, unused, out_2073781740870857366);
}
void car_H_28(double *state, double *unused, double *out_8549807012680833799) {
  H_28(state, unused, out_8549807012680833799);
}
void car_h_31(double *state, double *unused, double *out_6655495802830216040) {
  h_31(state, unused, out_6655495802830216040);
}
void car_H_31(double *state, double *unused, double *out_3817654430905494911) {
  H_31(state, unused, out_3817654430905494911);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
