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
void err_fun(double *nom_x, double *delta_x, double *out_5761297224620115278) {
   out_5761297224620115278[0] = delta_x[0] + nom_x[0];
   out_5761297224620115278[1] = delta_x[1] + nom_x[1];
   out_5761297224620115278[2] = delta_x[2] + nom_x[2];
   out_5761297224620115278[3] = delta_x[3] + nom_x[3];
   out_5761297224620115278[4] = delta_x[4] + nom_x[4];
   out_5761297224620115278[5] = delta_x[5] + nom_x[5];
   out_5761297224620115278[6] = delta_x[6] + nom_x[6];
   out_5761297224620115278[7] = delta_x[7] + nom_x[7];
   out_5761297224620115278[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8417861393122587897) {
   out_8417861393122587897[0] = -nom_x[0] + true_x[0];
   out_8417861393122587897[1] = -nom_x[1] + true_x[1];
   out_8417861393122587897[2] = -nom_x[2] + true_x[2];
   out_8417861393122587897[3] = -nom_x[3] + true_x[3];
   out_8417861393122587897[4] = -nom_x[4] + true_x[4];
   out_8417861393122587897[5] = -nom_x[5] + true_x[5];
   out_8417861393122587897[6] = -nom_x[6] + true_x[6];
   out_8417861393122587897[7] = -nom_x[7] + true_x[7];
   out_8417861393122587897[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_654057561305791481) {
   out_654057561305791481[0] = 1.0;
   out_654057561305791481[1] = 0.0;
   out_654057561305791481[2] = 0.0;
   out_654057561305791481[3] = 0.0;
   out_654057561305791481[4] = 0.0;
   out_654057561305791481[5] = 0.0;
   out_654057561305791481[6] = 0.0;
   out_654057561305791481[7] = 0.0;
   out_654057561305791481[8] = 0.0;
   out_654057561305791481[9] = 0.0;
   out_654057561305791481[10] = 1.0;
   out_654057561305791481[11] = 0.0;
   out_654057561305791481[12] = 0.0;
   out_654057561305791481[13] = 0.0;
   out_654057561305791481[14] = 0.0;
   out_654057561305791481[15] = 0.0;
   out_654057561305791481[16] = 0.0;
   out_654057561305791481[17] = 0.0;
   out_654057561305791481[18] = 0.0;
   out_654057561305791481[19] = 0.0;
   out_654057561305791481[20] = 1.0;
   out_654057561305791481[21] = 0.0;
   out_654057561305791481[22] = 0.0;
   out_654057561305791481[23] = 0.0;
   out_654057561305791481[24] = 0.0;
   out_654057561305791481[25] = 0.0;
   out_654057561305791481[26] = 0.0;
   out_654057561305791481[27] = 0.0;
   out_654057561305791481[28] = 0.0;
   out_654057561305791481[29] = 0.0;
   out_654057561305791481[30] = 1.0;
   out_654057561305791481[31] = 0.0;
   out_654057561305791481[32] = 0.0;
   out_654057561305791481[33] = 0.0;
   out_654057561305791481[34] = 0.0;
   out_654057561305791481[35] = 0.0;
   out_654057561305791481[36] = 0.0;
   out_654057561305791481[37] = 0.0;
   out_654057561305791481[38] = 0.0;
   out_654057561305791481[39] = 0.0;
   out_654057561305791481[40] = 1.0;
   out_654057561305791481[41] = 0.0;
   out_654057561305791481[42] = 0.0;
   out_654057561305791481[43] = 0.0;
   out_654057561305791481[44] = 0.0;
   out_654057561305791481[45] = 0.0;
   out_654057561305791481[46] = 0.0;
   out_654057561305791481[47] = 0.0;
   out_654057561305791481[48] = 0.0;
   out_654057561305791481[49] = 0.0;
   out_654057561305791481[50] = 1.0;
   out_654057561305791481[51] = 0.0;
   out_654057561305791481[52] = 0.0;
   out_654057561305791481[53] = 0.0;
   out_654057561305791481[54] = 0.0;
   out_654057561305791481[55] = 0.0;
   out_654057561305791481[56] = 0.0;
   out_654057561305791481[57] = 0.0;
   out_654057561305791481[58] = 0.0;
   out_654057561305791481[59] = 0.0;
   out_654057561305791481[60] = 1.0;
   out_654057561305791481[61] = 0.0;
   out_654057561305791481[62] = 0.0;
   out_654057561305791481[63] = 0.0;
   out_654057561305791481[64] = 0.0;
   out_654057561305791481[65] = 0.0;
   out_654057561305791481[66] = 0.0;
   out_654057561305791481[67] = 0.0;
   out_654057561305791481[68] = 0.0;
   out_654057561305791481[69] = 0.0;
   out_654057561305791481[70] = 1.0;
   out_654057561305791481[71] = 0.0;
   out_654057561305791481[72] = 0.0;
   out_654057561305791481[73] = 0.0;
   out_654057561305791481[74] = 0.0;
   out_654057561305791481[75] = 0.0;
   out_654057561305791481[76] = 0.0;
   out_654057561305791481[77] = 0.0;
   out_654057561305791481[78] = 0.0;
   out_654057561305791481[79] = 0.0;
   out_654057561305791481[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2684224432343931176) {
   out_2684224432343931176[0] = state[0];
   out_2684224432343931176[1] = state[1];
   out_2684224432343931176[2] = state[2];
   out_2684224432343931176[3] = state[3];
   out_2684224432343931176[4] = state[4];
   out_2684224432343931176[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2684224432343931176[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2684224432343931176[7] = state[7];
   out_2684224432343931176[8] = state[8];
}
void F_fun(double *state, double dt, double *out_55750085971678647) {
   out_55750085971678647[0] = 1;
   out_55750085971678647[1] = 0;
   out_55750085971678647[2] = 0;
   out_55750085971678647[3] = 0;
   out_55750085971678647[4] = 0;
   out_55750085971678647[5] = 0;
   out_55750085971678647[6] = 0;
   out_55750085971678647[7] = 0;
   out_55750085971678647[8] = 0;
   out_55750085971678647[9] = 0;
   out_55750085971678647[10] = 1;
   out_55750085971678647[11] = 0;
   out_55750085971678647[12] = 0;
   out_55750085971678647[13] = 0;
   out_55750085971678647[14] = 0;
   out_55750085971678647[15] = 0;
   out_55750085971678647[16] = 0;
   out_55750085971678647[17] = 0;
   out_55750085971678647[18] = 0;
   out_55750085971678647[19] = 0;
   out_55750085971678647[20] = 1;
   out_55750085971678647[21] = 0;
   out_55750085971678647[22] = 0;
   out_55750085971678647[23] = 0;
   out_55750085971678647[24] = 0;
   out_55750085971678647[25] = 0;
   out_55750085971678647[26] = 0;
   out_55750085971678647[27] = 0;
   out_55750085971678647[28] = 0;
   out_55750085971678647[29] = 0;
   out_55750085971678647[30] = 1;
   out_55750085971678647[31] = 0;
   out_55750085971678647[32] = 0;
   out_55750085971678647[33] = 0;
   out_55750085971678647[34] = 0;
   out_55750085971678647[35] = 0;
   out_55750085971678647[36] = 0;
   out_55750085971678647[37] = 0;
   out_55750085971678647[38] = 0;
   out_55750085971678647[39] = 0;
   out_55750085971678647[40] = 1;
   out_55750085971678647[41] = 0;
   out_55750085971678647[42] = 0;
   out_55750085971678647[43] = 0;
   out_55750085971678647[44] = 0;
   out_55750085971678647[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_55750085971678647[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_55750085971678647[47] = -dt*stiffness_front*state[0]/state[1];
   out_55750085971678647[48] = -dt*stiffness_front*state[0]/state[1];
   out_55750085971678647[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_55750085971678647[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_55750085971678647[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_55750085971678647[52] = dt*stiffness_front*state[0]/state[1];
   out_55750085971678647[53] = -9.8100000000000005*dt;
   out_55750085971678647[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_55750085971678647[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_55750085971678647[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_55750085971678647[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_55750085971678647[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_55750085971678647[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_55750085971678647[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_55750085971678647[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_55750085971678647[62] = 0;
   out_55750085971678647[63] = 0;
   out_55750085971678647[64] = 0;
   out_55750085971678647[65] = 0;
   out_55750085971678647[66] = 0;
   out_55750085971678647[67] = 0;
   out_55750085971678647[68] = 0;
   out_55750085971678647[69] = 0;
   out_55750085971678647[70] = 1;
   out_55750085971678647[71] = 0;
   out_55750085971678647[72] = 0;
   out_55750085971678647[73] = 0;
   out_55750085971678647[74] = 0;
   out_55750085971678647[75] = 0;
   out_55750085971678647[76] = 0;
   out_55750085971678647[77] = 0;
   out_55750085971678647[78] = 0;
   out_55750085971678647[79] = 0;
   out_55750085971678647[80] = 1;
}
void h_25(double *state, double *unused, double *out_8423244857365624074) {
   out_8423244857365624074[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2868923088683700196) {
   out_2868923088683700196[0] = 0;
   out_2868923088683700196[1] = 0;
   out_2868923088683700196[2] = 0;
   out_2868923088683700196[3] = 0;
   out_2868923088683700196[4] = 0;
   out_2868923088683700196[5] = 0;
   out_2868923088683700196[6] = 1;
   out_2868923088683700196[7] = 0;
   out_2868923088683700196[8] = 0;
}
void h_24(double *state, double *unused, double *out_99847723384345678) {
   out_99847723384345678[0] = state[4];
   out_99847723384345678[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8159429351348924527) {
   out_8159429351348924527[0] = 0;
   out_8159429351348924527[1] = 0;
   out_8159429351348924527[2] = 0;
   out_8159429351348924527[3] = 0;
   out_8159429351348924527[4] = 1;
   out_8159429351348924527[5] = 0;
   out_8159429351348924527[6] = 0;
   out_8159429351348924527[7] = 0;
   out_8159429351348924527[8] = 0;
   out_8159429351348924527[9] = 0;
   out_8159429351348924527[10] = 0;
   out_8159429351348924527[11] = 0;
   out_8159429351348924527[12] = 0;
   out_8159429351348924527[13] = 0;
   out_8159429351348924527[14] = 1;
   out_8159429351348924527[15] = 0;
   out_8159429351348924527[16] = 0;
   out_8159429351348924527[17] = 0;
}
void h_30(double *state, double *unused, double *out_8698438919650129963) {
   out_8698438919650129963[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8661130643534234665) {
   out_8661130643534234665[0] = 0;
   out_8661130643534234665[1] = 0;
   out_8661130643534234665[2] = 0;
   out_8661130643534234665[3] = 0;
   out_8661130643534234665[4] = 1;
   out_8661130643534234665[5] = 0;
   out_8661130643534234665[6] = 0;
   out_8661130643534234665[7] = 0;
   out_8661130643534234665[8] = 0;
}
void h_26(double *state, double *unused, double *out_7143899833250724002) {
   out_7143899833250724002[0] = state[7];
}
void H_26(double *state, double *unused, double *out_872580230190356028) {
   out_872580230190356028[0] = 0;
   out_872580230190356028[1] = 0;
   out_872580230190356028[2] = 0;
   out_872580230190356028[3] = 0;
   out_872580230190356028[4] = 0;
   out_872580230190356028[5] = 0;
   out_872580230190356028[6] = 0;
   out_872580230190356028[7] = 1;
   out_872580230190356028[8] = 0;
}
void h_27(double *state, double *unused, double *out_7255501056289482337) {
   out_7255501056289482337[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7610850118374892040) {
   out_7610850118374892040[0] = 0;
   out_7610850118374892040[1] = 0;
   out_7610850118374892040[2] = 0;
   out_7610850118374892040[3] = 1;
   out_7610850118374892040[4] = 0;
   out_7610850118374892040[5] = 0;
   out_7610850118374892040[6] = 0;
   out_7610850118374892040[7] = 0;
   out_7610850118374892040[8] = 0;
}
void h_29(double *state, double *unused, double *out_5661652868205797278) {
   out_5661652868205797278[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8150899299219842481) {
   out_8150899299219842481[0] = 0;
   out_8150899299219842481[1] = 1;
   out_8150899299219842481[2] = 0;
   out_8150899299219842481[3] = 0;
   out_8150899299219842481[4] = 0;
   out_8150899299219842481[5] = 0;
   out_8150899299219842481[6] = 0;
   out_8150899299219842481[7] = 0;
   out_8150899299219842481[8] = 0;
}
void h_28(double *state, double *unused, double *out_8083050889140439156) {
   out_8083050889140439156[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5213445757420178561) {
   out_5213445757420178561[0] = 1;
   out_5213445757420178561[1] = 0;
   out_5213445757420178561[2] = 0;
   out_5213445757420178561[3] = 0;
   out_5213445757420178561[4] = 0;
   out_5213445757420178561[5] = 0;
   out_5213445757420178561[6] = 0;
   out_5213445757420178561[7] = 0;
   out_5213445757420178561[8] = 0;
}
void h_31(double *state, double *unused, double *out_5475518867010139113) {
   out_5475518867010139113[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2899569050560660624) {
   out_2899569050560660624[0] = 0;
   out_2899569050560660624[1] = 0;
   out_2899569050560660624[2] = 0;
   out_2899569050560660624[3] = 0;
   out_2899569050560660624[4] = 0;
   out_2899569050560660624[5] = 0;
   out_2899569050560660624[6] = 0;
   out_2899569050560660624[7] = 0;
   out_2899569050560660624[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5761297224620115278) {
  err_fun(nom_x, delta_x, out_5761297224620115278);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8417861393122587897) {
  inv_err_fun(nom_x, true_x, out_8417861393122587897);
}
void car_H_mod_fun(double *state, double *out_654057561305791481) {
  H_mod_fun(state, out_654057561305791481);
}
void car_f_fun(double *state, double dt, double *out_2684224432343931176) {
  f_fun(state,  dt, out_2684224432343931176);
}
void car_F_fun(double *state, double dt, double *out_55750085971678647) {
  F_fun(state,  dt, out_55750085971678647);
}
void car_h_25(double *state, double *unused, double *out_8423244857365624074) {
  h_25(state, unused, out_8423244857365624074);
}
void car_H_25(double *state, double *unused, double *out_2868923088683700196) {
  H_25(state, unused, out_2868923088683700196);
}
void car_h_24(double *state, double *unused, double *out_99847723384345678) {
  h_24(state, unused, out_99847723384345678);
}
void car_H_24(double *state, double *unused, double *out_8159429351348924527) {
  H_24(state, unused, out_8159429351348924527);
}
void car_h_30(double *state, double *unused, double *out_8698438919650129963) {
  h_30(state, unused, out_8698438919650129963);
}
void car_H_30(double *state, double *unused, double *out_8661130643534234665) {
  H_30(state, unused, out_8661130643534234665);
}
void car_h_26(double *state, double *unused, double *out_7143899833250724002) {
  h_26(state, unused, out_7143899833250724002);
}
void car_H_26(double *state, double *unused, double *out_872580230190356028) {
  H_26(state, unused, out_872580230190356028);
}
void car_h_27(double *state, double *unused, double *out_7255501056289482337) {
  h_27(state, unused, out_7255501056289482337);
}
void car_H_27(double *state, double *unused, double *out_7610850118374892040) {
  H_27(state, unused, out_7610850118374892040);
}
void car_h_29(double *state, double *unused, double *out_5661652868205797278) {
  h_29(state, unused, out_5661652868205797278);
}
void car_H_29(double *state, double *unused, double *out_8150899299219842481) {
  H_29(state, unused, out_8150899299219842481);
}
void car_h_28(double *state, double *unused, double *out_8083050889140439156) {
  h_28(state, unused, out_8083050889140439156);
}
void car_H_28(double *state, double *unused, double *out_5213445757420178561) {
  H_28(state, unused, out_5213445757420178561);
}
void car_h_31(double *state, double *unused, double *out_5475518867010139113) {
  h_31(state, unused, out_5475518867010139113);
}
void car_H_31(double *state, double *unused, double *out_2899569050560660624) {
  H_31(state, unused, out_2899569050560660624);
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
