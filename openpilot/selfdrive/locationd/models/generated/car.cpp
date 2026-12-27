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
void err_fun(double *nom_x, double *delta_x, double *out_7064526935996425942) {
   out_7064526935996425942[0] = delta_x[0] + nom_x[0];
   out_7064526935996425942[1] = delta_x[1] + nom_x[1];
   out_7064526935996425942[2] = delta_x[2] + nom_x[2];
   out_7064526935996425942[3] = delta_x[3] + nom_x[3];
   out_7064526935996425942[4] = delta_x[4] + nom_x[4];
   out_7064526935996425942[5] = delta_x[5] + nom_x[5];
   out_7064526935996425942[6] = delta_x[6] + nom_x[6];
   out_7064526935996425942[7] = delta_x[7] + nom_x[7];
   out_7064526935996425942[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6193412146598333713) {
   out_6193412146598333713[0] = -nom_x[0] + true_x[0];
   out_6193412146598333713[1] = -nom_x[1] + true_x[1];
   out_6193412146598333713[2] = -nom_x[2] + true_x[2];
   out_6193412146598333713[3] = -nom_x[3] + true_x[3];
   out_6193412146598333713[4] = -nom_x[4] + true_x[4];
   out_6193412146598333713[5] = -nom_x[5] + true_x[5];
   out_6193412146598333713[6] = -nom_x[6] + true_x[6];
   out_6193412146598333713[7] = -nom_x[7] + true_x[7];
   out_6193412146598333713[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7322237575284924321) {
   out_7322237575284924321[0] = 1.0;
   out_7322237575284924321[1] = 0.0;
   out_7322237575284924321[2] = 0.0;
   out_7322237575284924321[3] = 0.0;
   out_7322237575284924321[4] = 0.0;
   out_7322237575284924321[5] = 0.0;
   out_7322237575284924321[6] = 0.0;
   out_7322237575284924321[7] = 0.0;
   out_7322237575284924321[8] = 0.0;
   out_7322237575284924321[9] = 0.0;
   out_7322237575284924321[10] = 1.0;
   out_7322237575284924321[11] = 0.0;
   out_7322237575284924321[12] = 0.0;
   out_7322237575284924321[13] = 0.0;
   out_7322237575284924321[14] = 0.0;
   out_7322237575284924321[15] = 0.0;
   out_7322237575284924321[16] = 0.0;
   out_7322237575284924321[17] = 0.0;
   out_7322237575284924321[18] = 0.0;
   out_7322237575284924321[19] = 0.0;
   out_7322237575284924321[20] = 1.0;
   out_7322237575284924321[21] = 0.0;
   out_7322237575284924321[22] = 0.0;
   out_7322237575284924321[23] = 0.0;
   out_7322237575284924321[24] = 0.0;
   out_7322237575284924321[25] = 0.0;
   out_7322237575284924321[26] = 0.0;
   out_7322237575284924321[27] = 0.0;
   out_7322237575284924321[28] = 0.0;
   out_7322237575284924321[29] = 0.0;
   out_7322237575284924321[30] = 1.0;
   out_7322237575284924321[31] = 0.0;
   out_7322237575284924321[32] = 0.0;
   out_7322237575284924321[33] = 0.0;
   out_7322237575284924321[34] = 0.0;
   out_7322237575284924321[35] = 0.0;
   out_7322237575284924321[36] = 0.0;
   out_7322237575284924321[37] = 0.0;
   out_7322237575284924321[38] = 0.0;
   out_7322237575284924321[39] = 0.0;
   out_7322237575284924321[40] = 1.0;
   out_7322237575284924321[41] = 0.0;
   out_7322237575284924321[42] = 0.0;
   out_7322237575284924321[43] = 0.0;
   out_7322237575284924321[44] = 0.0;
   out_7322237575284924321[45] = 0.0;
   out_7322237575284924321[46] = 0.0;
   out_7322237575284924321[47] = 0.0;
   out_7322237575284924321[48] = 0.0;
   out_7322237575284924321[49] = 0.0;
   out_7322237575284924321[50] = 1.0;
   out_7322237575284924321[51] = 0.0;
   out_7322237575284924321[52] = 0.0;
   out_7322237575284924321[53] = 0.0;
   out_7322237575284924321[54] = 0.0;
   out_7322237575284924321[55] = 0.0;
   out_7322237575284924321[56] = 0.0;
   out_7322237575284924321[57] = 0.0;
   out_7322237575284924321[58] = 0.0;
   out_7322237575284924321[59] = 0.0;
   out_7322237575284924321[60] = 1.0;
   out_7322237575284924321[61] = 0.0;
   out_7322237575284924321[62] = 0.0;
   out_7322237575284924321[63] = 0.0;
   out_7322237575284924321[64] = 0.0;
   out_7322237575284924321[65] = 0.0;
   out_7322237575284924321[66] = 0.0;
   out_7322237575284924321[67] = 0.0;
   out_7322237575284924321[68] = 0.0;
   out_7322237575284924321[69] = 0.0;
   out_7322237575284924321[70] = 1.0;
   out_7322237575284924321[71] = 0.0;
   out_7322237575284924321[72] = 0.0;
   out_7322237575284924321[73] = 0.0;
   out_7322237575284924321[74] = 0.0;
   out_7322237575284924321[75] = 0.0;
   out_7322237575284924321[76] = 0.0;
   out_7322237575284924321[77] = 0.0;
   out_7322237575284924321[78] = 0.0;
   out_7322237575284924321[79] = 0.0;
   out_7322237575284924321[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3457206347246311812) {
   out_3457206347246311812[0] = state[0];
   out_3457206347246311812[1] = state[1];
   out_3457206347246311812[2] = state[2];
   out_3457206347246311812[3] = state[3];
   out_3457206347246311812[4] = state[4];
   out_3457206347246311812[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3457206347246311812[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3457206347246311812[7] = state[7];
   out_3457206347246311812[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1106016241641537189) {
   out_1106016241641537189[0] = 1;
   out_1106016241641537189[1] = 0;
   out_1106016241641537189[2] = 0;
   out_1106016241641537189[3] = 0;
   out_1106016241641537189[4] = 0;
   out_1106016241641537189[5] = 0;
   out_1106016241641537189[6] = 0;
   out_1106016241641537189[7] = 0;
   out_1106016241641537189[8] = 0;
   out_1106016241641537189[9] = 0;
   out_1106016241641537189[10] = 1;
   out_1106016241641537189[11] = 0;
   out_1106016241641537189[12] = 0;
   out_1106016241641537189[13] = 0;
   out_1106016241641537189[14] = 0;
   out_1106016241641537189[15] = 0;
   out_1106016241641537189[16] = 0;
   out_1106016241641537189[17] = 0;
   out_1106016241641537189[18] = 0;
   out_1106016241641537189[19] = 0;
   out_1106016241641537189[20] = 1;
   out_1106016241641537189[21] = 0;
   out_1106016241641537189[22] = 0;
   out_1106016241641537189[23] = 0;
   out_1106016241641537189[24] = 0;
   out_1106016241641537189[25] = 0;
   out_1106016241641537189[26] = 0;
   out_1106016241641537189[27] = 0;
   out_1106016241641537189[28] = 0;
   out_1106016241641537189[29] = 0;
   out_1106016241641537189[30] = 1;
   out_1106016241641537189[31] = 0;
   out_1106016241641537189[32] = 0;
   out_1106016241641537189[33] = 0;
   out_1106016241641537189[34] = 0;
   out_1106016241641537189[35] = 0;
   out_1106016241641537189[36] = 0;
   out_1106016241641537189[37] = 0;
   out_1106016241641537189[38] = 0;
   out_1106016241641537189[39] = 0;
   out_1106016241641537189[40] = 1;
   out_1106016241641537189[41] = 0;
   out_1106016241641537189[42] = 0;
   out_1106016241641537189[43] = 0;
   out_1106016241641537189[44] = 0;
   out_1106016241641537189[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_1106016241641537189[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_1106016241641537189[47] = -dt*stiffness_front*state[0]/state[1];
   out_1106016241641537189[48] = -dt*stiffness_front*state[0]/state[1];
   out_1106016241641537189[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_1106016241641537189[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_1106016241641537189[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_1106016241641537189[52] = dt*stiffness_front*state[0]/state[1];
   out_1106016241641537189[53] = -9.8100000000000005*dt;
   out_1106016241641537189[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1106016241641537189[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1106016241641537189[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1106016241641537189[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1106016241641537189[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1106016241641537189[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1106016241641537189[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1106016241641537189[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1106016241641537189[62] = 0;
   out_1106016241641537189[63] = 0;
   out_1106016241641537189[64] = 0;
   out_1106016241641537189[65] = 0;
   out_1106016241641537189[66] = 0;
   out_1106016241641537189[67] = 0;
   out_1106016241641537189[68] = 0;
   out_1106016241641537189[69] = 0;
   out_1106016241641537189[70] = 1;
   out_1106016241641537189[71] = 0;
   out_1106016241641537189[72] = 0;
   out_1106016241641537189[73] = 0;
   out_1106016241641537189[74] = 0;
   out_1106016241641537189[75] = 0;
   out_1106016241641537189[76] = 0;
   out_1106016241641537189[77] = 0;
   out_1106016241641537189[78] = 0;
   out_1106016241641537189[79] = 0;
   out_1106016241641537189[80] = 1;
}
void h_25(double *state, double *unused, double *out_401687683127168006) {
   out_401687683127168006[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7827572017485221033) {
   out_7827572017485221033[0] = 0;
   out_7827572017485221033[1] = 0;
   out_7827572017485221033[2] = 0;
   out_7827572017485221033[3] = 0;
   out_7827572017485221033[4] = 0;
   out_7827572017485221033[5] = 0;
   out_7827572017485221033[6] = 1;
   out_7827572017485221033[7] = 0;
   out_7827572017485221033[8] = 0;
}
void h_24(double *state, double *unused, double *out_2653746104991952053) {
   out_2653746104991952053[0] = state[4];
   out_2653746104991952053[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4043600249632812482) {
   out_4043600249632812482[0] = 0;
   out_4043600249632812482[1] = 0;
   out_4043600249632812482[2] = 0;
   out_4043600249632812482[3] = 0;
   out_4043600249632812482[4] = 1;
   out_4043600249632812482[5] = 0;
   out_4043600249632812482[6] = 0;
   out_4043600249632812482[7] = 0;
   out_4043600249632812482[8] = 0;
   out_4043600249632812482[9] = 0;
   out_4043600249632812482[10] = 0;
   out_4043600249632812482[11] = 0;
   out_4043600249632812482[12] = 0;
   out_4043600249632812482[13] = 0;
   out_4043600249632812482[14] = 1;
   out_4043600249632812482[15] = 0;
   out_4043600249632812482[16] = 0;
   out_4043600249632812482[17] = 0;
}
void h_30(double *state, double *unused, double *out_6369147543223182930) {
   out_6369147543223182930[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3702481714732713828) {
   out_3702481714732713828[0] = 0;
   out_3702481714732713828[1] = 0;
   out_3702481714732713828[2] = 0;
   out_3702481714732713828[3] = 0;
   out_3702481714732713828[4] = 1;
   out_3702481714732713828[5] = 0;
   out_3702481714732713828[6] = 0;
   out_3702481714732713828[7] = 0;
   out_3702481714732713828[8] = 0;
}
void h_26(double *state, double *unused, double *out_3281287066220371546) {
   out_3281287066220371546[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4086068698611164809) {
   out_4086068698611164809[0] = 0;
   out_4086068698611164809[1] = 0;
   out_4086068698611164809[2] = 0;
   out_4086068698611164809[3] = 0;
   out_4086068698611164809[4] = 0;
   out_4086068698611164809[5] = 0;
   out_4086068698611164809[6] = 0;
   out_4086068698611164809[7] = 1;
   out_4086068698611164809[8] = 0;
}
void h_27(double *state, double *unused, double *out_147901368124042960) {
   out_147901368124042960[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5877245026533138739) {
   out_5877245026533138739[0] = 0;
   out_5877245026533138739[1] = 0;
   out_5877245026533138739[2] = 0;
   out_5877245026533138739[3] = 1;
   out_5877245026533138739[4] = 0;
   out_5877245026533138739[5] = 0;
   out_5877245026533138739[6] = 0;
   out_5877245026533138739[7] = 0;
   out_5877245026533138739[8] = 0;
}
void h_29(double *state, double *unused, double *out_1943786627924951397) {
   out_1943786627924951397[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3192250370418321644) {
   out_3192250370418321644[0] = 0;
   out_3192250370418321644[1] = 1;
   out_3192250370418321644[2] = 0;
   out_3192250370418321644[3] = 0;
   out_3192250370418321644[4] = 0;
   out_3192250370418321644[5] = 0;
   out_3192250370418321644[6] = 0;
   out_3192250370418321644[7] = 0;
   out_3192250370418321644[8] = 0;
}
void h_28(double *state, double *unused, double *out_6251140149289806186) {
   out_6251140149289806186[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5773737303237331270) {
   out_5773737303237331270[0] = 1;
   out_5773737303237331270[1] = 0;
   out_5773737303237331270[2] = 0;
   out_5773737303237331270[3] = 0;
   out_5773737303237331270[4] = 0;
   out_5773737303237331270[5] = 0;
   out_5773737303237331270[6] = 0;
   out_5773737303237331270[7] = 0;
   out_5773737303237331270[8] = 0;
}
void h_31(double *state, double *unused, double *out_9041565159845709890) {
   out_9041565159845709890[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7858217979362181461) {
   out_7858217979362181461[0] = 0;
   out_7858217979362181461[1] = 0;
   out_7858217979362181461[2] = 0;
   out_7858217979362181461[3] = 0;
   out_7858217979362181461[4] = 0;
   out_7858217979362181461[5] = 0;
   out_7858217979362181461[6] = 0;
   out_7858217979362181461[7] = 0;
   out_7858217979362181461[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7064526935996425942) {
  err_fun(nom_x, delta_x, out_7064526935996425942);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6193412146598333713) {
  inv_err_fun(nom_x, true_x, out_6193412146598333713);
}
void car_H_mod_fun(double *state, double *out_7322237575284924321) {
  H_mod_fun(state, out_7322237575284924321);
}
void car_f_fun(double *state, double dt, double *out_3457206347246311812) {
  f_fun(state,  dt, out_3457206347246311812);
}
void car_F_fun(double *state, double dt, double *out_1106016241641537189) {
  F_fun(state,  dt, out_1106016241641537189);
}
void car_h_25(double *state, double *unused, double *out_401687683127168006) {
  h_25(state, unused, out_401687683127168006);
}
void car_H_25(double *state, double *unused, double *out_7827572017485221033) {
  H_25(state, unused, out_7827572017485221033);
}
void car_h_24(double *state, double *unused, double *out_2653746104991952053) {
  h_24(state, unused, out_2653746104991952053);
}
void car_H_24(double *state, double *unused, double *out_4043600249632812482) {
  H_24(state, unused, out_4043600249632812482);
}
void car_h_30(double *state, double *unused, double *out_6369147543223182930) {
  h_30(state, unused, out_6369147543223182930);
}
void car_H_30(double *state, double *unused, double *out_3702481714732713828) {
  H_30(state, unused, out_3702481714732713828);
}
void car_h_26(double *state, double *unused, double *out_3281287066220371546) {
  h_26(state, unused, out_3281287066220371546);
}
void car_H_26(double *state, double *unused, double *out_4086068698611164809) {
  H_26(state, unused, out_4086068698611164809);
}
void car_h_27(double *state, double *unused, double *out_147901368124042960) {
  h_27(state, unused, out_147901368124042960);
}
void car_H_27(double *state, double *unused, double *out_5877245026533138739) {
  H_27(state, unused, out_5877245026533138739);
}
void car_h_29(double *state, double *unused, double *out_1943786627924951397) {
  h_29(state, unused, out_1943786627924951397);
}
void car_H_29(double *state, double *unused, double *out_3192250370418321644) {
  H_29(state, unused, out_3192250370418321644);
}
void car_h_28(double *state, double *unused, double *out_6251140149289806186) {
  h_28(state, unused, out_6251140149289806186);
}
void car_H_28(double *state, double *unused, double *out_5773737303237331270) {
  H_28(state, unused, out_5773737303237331270);
}
void car_h_31(double *state, double *unused, double *out_9041565159845709890) {
  h_31(state, unused, out_9041565159845709890);
}
void car_H_31(double *state, double *unused, double *out_7858217979362181461) {
  H_31(state, unused, out_7858217979362181461);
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
