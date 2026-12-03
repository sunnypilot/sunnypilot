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
void err_fun(double *nom_x, double *delta_x, double *out_3320151325291654064) {
   out_3320151325291654064[0] = delta_x[0] + nom_x[0];
   out_3320151325291654064[1] = delta_x[1] + nom_x[1];
   out_3320151325291654064[2] = delta_x[2] + nom_x[2];
   out_3320151325291654064[3] = delta_x[3] + nom_x[3];
   out_3320151325291654064[4] = delta_x[4] + nom_x[4];
   out_3320151325291654064[5] = delta_x[5] + nom_x[5];
   out_3320151325291654064[6] = delta_x[6] + nom_x[6];
   out_3320151325291654064[7] = delta_x[7] + nom_x[7];
   out_3320151325291654064[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_72833510668247370) {
   out_72833510668247370[0] = -nom_x[0] + true_x[0];
   out_72833510668247370[1] = -nom_x[1] + true_x[1];
   out_72833510668247370[2] = -nom_x[2] + true_x[2];
   out_72833510668247370[3] = -nom_x[3] + true_x[3];
   out_72833510668247370[4] = -nom_x[4] + true_x[4];
   out_72833510668247370[5] = -nom_x[5] + true_x[5];
   out_72833510668247370[6] = -nom_x[6] + true_x[6];
   out_72833510668247370[7] = -nom_x[7] + true_x[7];
   out_72833510668247370[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3394334531591336849) {
   out_3394334531591336849[0] = 1.0;
   out_3394334531591336849[1] = 0.0;
   out_3394334531591336849[2] = 0.0;
   out_3394334531591336849[3] = 0.0;
   out_3394334531591336849[4] = 0.0;
   out_3394334531591336849[5] = 0.0;
   out_3394334531591336849[6] = 0.0;
   out_3394334531591336849[7] = 0.0;
   out_3394334531591336849[8] = 0.0;
   out_3394334531591336849[9] = 0.0;
   out_3394334531591336849[10] = 1.0;
   out_3394334531591336849[11] = 0.0;
   out_3394334531591336849[12] = 0.0;
   out_3394334531591336849[13] = 0.0;
   out_3394334531591336849[14] = 0.0;
   out_3394334531591336849[15] = 0.0;
   out_3394334531591336849[16] = 0.0;
   out_3394334531591336849[17] = 0.0;
   out_3394334531591336849[18] = 0.0;
   out_3394334531591336849[19] = 0.0;
   out_3394334531591336849[20] = 1.0;
   out_3394334531591336849[21] = 0.0;
   out_3394334531591336849[22] = 0.0;
   out_3394334531591336849[23] = 0.0;
   out_3394334531591336849[24] = 0.0;
   out_3394334531591336849[25] = 0.0;
   out_3394334531591336849[26] = 0.0;
   out_3394334531591336849[27] = 0.0;
   out_3394334531591336849[28] = 0.0;
   out_3394334531591336849[29] = 0.0;
   out_3394334531591336849[30] = 1.0;
   out_3394334531591336849[31] = 0.0;
   out_3394334531591336849[32] = 0.0;
   out_3394334531591336849[33] = 0.0;
   out_3394334531591336849[34] = 0.0;
   out_3394334531591336849[35] = 0.0;
   out_3394334531591336849[36] = 0.0;
   out_3394334531591336849[37] = 0.0;
   out_3394334531591336849[38] = 0.0;
   out_3394334531591336849[39] = 0.0;
   out_3394334531591336849[40] = 1.0;
   out_3394334531591336849[41] = 0.0;
   out_3394334531591336849[42] = 0.0;
   out_3394334531591336849[43] = 0.0;
   out_3394334531591336849[44] = 0.0;
   out_3394334531591336849[45] = 0.0;
   out_3394334531591336849[46] = 0.0;
   out_3394334531591336849[47] = 0.0;
   out_3394334531591336849[48] = 0.0;
   out_3394334531591336849[49] = 0.0;
   out_3394334531591336849[50] = 1.0;
   out_3394334531591336849[51] = 0.0;
   out_3394334531591336849[52] = 0.0;
   out_3394334531591336849[53] = 0.0;
   out_3394334531591336849[54] = 0.0;
   out_3394334531591336849[55] = 0.0;
   out_3394334531591336849[56] = 0.0;
   out_3394334531591336849[57] = 0.0;
   out_3394334531591336849[58] = 0.0;
   out_3394334531591336849[59] = 0.0;
   out_3394334531591336849[60] = 1.0;
   out_3394334531591336849[61] = 0.0;
   out_3394334531591336849[62] = 0.0;
   out_3394334531591336849[63] = 0.0;
   out_3394334531591336849[64] = 0.0;
   out_3394334531591336849[65] = 0.0;
   out_3394334531591336849[66] = 0.0;
   out_3394334531591336849[67] = 0.0;
   out_3394334531591336849[68] = 0.0;
   out_3394334531591336849[69] = 0.0;
   out_3394334531591336849[70] = 1.0;
   out_3394334531591336849[71] = 0.0;
   out_3394334531591336849[72] = 0.0;
   out_3394334531591336849[73] = 0.0;
   out_3394334531591336849[74] = 0.0;
   out_3394334531591336849[75] = 0.0;
   out_3394334531591336849[76] = 0.0;
   out_3394334531591336849[77] = 0.0;
   out_3394334531591336849[78] = 0.0;
   out_3394334531591336849[79] = 0.0;
   out_3394334531591336849[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3570144551362009411) {
   out_3570144551362009411[0] = state[0];
   out_3570144551362009411[1] = state[1];
   out_3570144551362009411[2] = state[2];
   out_3570144551362009411[3] = state[3];
   out_3570144551362009411[4] = state[4];
   out_3570144551362009411[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3570144551362009411[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3570144551362009411[7] = state[7];
   out_3570144551362009411[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7630318943039441180) {
   out_7630318943039441180[0] = 1;
   out_7630318943039441180[1] = 0;
   out_7630318943039441180[2] = 0;
   out_7630318943039441180[3] = 0;
   out_7630318943039441180[4] = 0;
   out_7630318943039441180[5] = 0;
   out_7630318943039441180[6] = 0;
   out_7630318943039441180[7] = 0;
   out_7630318943039441180[8] = 0;
   out_7630318943039441180[9] = 0;
   out_7630318943039441180[10] = 1;
   out_7630318943039441180[11] = 0;
   out_7630318943039441180[12] = 0;
   out_7630318943039441180[13] = 0;
   out_7630318943039441180[14] = 0;
   out_7630318943039441180[15] = 0;
   out_7630318943039441180[16] = 0;
   out_7630318943039441180[17] = 0;
   out_7630318943039441180[18] = 0;
   out_7630318943039441180[19] = 0;
   out_7630318943039441180[20] = 1;
   out_7630318943039441180[21] = 0;
   out_7630318943039441180[22] = 0;
   out_7630318943039441180[23] = 0;
   out_7630318943039441180[24] = 0;
   out_7630318943039441180[25] = 0;
   out_7630318943039441180[26] = 0;
   out_7630318943039441180[27] = 0;
   out_7630318943039441180[28] = 0;
   out_7630318943039441180[29] = 0;
   out_7630318943039441180[30] = 1;
   out_7630318943039441180[31] = 0;
   out_7630318943039441180[32] = 0;
   out_7630318943039441180[33] = 0;
   out_7630318943039441180[34] = 0;
   out_7630318943039441180[35] = 0;
   out_7630318943039441180[36] = 0;
   out_7630318943039441180[37] = 0;
   out_7630318943039441180[38] = 0;
   out_7630318943039441180[39] = 0;
   out_7630318943039441180[40] = 1;
   out_7630318943039441180[41] = 0;
   out_7630318943039441180[42] = 0;
   out_7630318943039441180[43] = 0;
   out_7630318943039441180[44] = 0;
   out_7630318943039441180[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7630318943039441180[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7630318943039441180[47] = -dt*stiffness_front*state[0]/state[1];
   out_7630318943039441180[48] = -dt*stiffness_front*state[0]/state[1];
   out_7630318943039441180[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7630318943039441180[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7630318943039441180[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7630318943039441180[52] = dt*stiffness_front*state[0]/state[1];
   out_7630318943039441180[53] = -9.8100000000000005*dt;
   out_7630318943039441180[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7630318943039441180[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7630318943039441180[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7630318943039441180[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7630318943039441180[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7630318943039441180[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7630318943039441180[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7630318943039441180[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7630318943039441180[62] = 0;
   out_7630318943039441180[63] = 0;
   out_7630318943039441180[64] = 0;
   out_7630318943039441180[65] = 0;
   out_7630318943039441180[66] = 0;
   out_7630318943039441180[67] = 0;
   out_7630318943039441180[68] = 0;
   out_7630318943039441180[69] = 0;
   out_7630318943039441180[70] = 1;
   out_7630318943039441180[71] = 0;
   out_7630318943039441180[72] = 0;
   out_7630318943039441180[73] = 0;
   out_7630318943039441180[74] = 0;
   out_7630318943039441180[75] = 0;
   out_7630318943039441180[76] = 0;
   out_7630318943039441180[77] = 0;
   out_7630318943039441180[78] = 0;
   out_7630318943039441180[79] = 0;
   out_7630318943039441180[80] = 1;
}
void h_25(double *state, double *unused, double *out_5635322587846147937) {
   out_5635322587846147937[0] = state[6];
}
void H_25(double *state, double *unused, double *out_8189165374519205958) {
   out_8189165374519205958[0] = 0;
   out_8189165374519205958[1] = 0;
   out_8189165374519205958[2] = 0;
   out_8189165374519205958[3] = 0;
   out_8189165374519205958[4] = 0;
   out_8189165374519205958[5] = 0;
   out_8189165374519205958[6] = 1;
   out_8189165374519205958[7] = 0;
   out_8189165374519205958[8] = 0;
}
void h_24(double *state, double *unused, double *out_7940305620139466066) {
   out_7940305620139466066[0] = state[4];
   out_7940305620139466066[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8084929100184846092) {
   out_8084929100184846092[0] = 0;
   out_8084929100184846092[1] = 0;
   out_8084929100184846092[2] = 0;
   out_8084929100184846092[3] = 0;
   out_8084929100184846092[4] = 1;
   out_8084929100184846092[5] = 0;
   out_8084929100184846092[6] = 0;
   out_8084929100184846092[7] = 0;
   out_8084929100184846092[8] = 0;
   out_8084929100184846092[9] = 0;
   out_8084929100184846092[10] = 0;
   out_8084929100184846092[11] = 0;
   out_8084929100184846092[12] = 0;
   out_8084929100184846092[13] = 0;
   out_8084929100184846092[14] = 1;
   out_8084929100184846092[15] = 0;
   out_8084929100184846092[16] = 0;
   out_8084929100184846092[17] = 0;
}
void h_30(double *state, double *unused, double *out_6040586259513052743) {
   out_6040586259513052743[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5670832416011957331) {
   out_5670832416011957331[0] = 0;
   out_5670832416011957331[1] = 0;
   out_5670832416011957331[2] = 0;
   out_5670832416011957331[3] = 0;
   out_5670832416011957331[4] = 1;
   out_5670832416011957331[5] = 0;
   out_5670832416011957331[6] = 0;
   out_5670832416011957331[7] = 0;
   out_5670832416011957331[8] = 0;
}
void h_26(double *state, double *unused, double *out_1038912991852207098) {
   out_1038912991852207098[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6516075380316289434) {
   out_6516075380316289434[0] = 0;
   out_6516075380316289434[1] = 0;
   out_6516075380316289434[2] = 0;
   out_6516075380316289434[3] = 0;
   out_6516075380316289434[4] = 0;
   out_6516075380316289434[5] = 0;
   out_6516075380316289434[6] = 0;
   out_6516075380316289434[7] = 1;
   out_6516075380316289434[8] = 0;
}
void h_27(double *state, double *unused, double *out_7407283234808898) {
   out_7407283234808898[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7845595727812382242) {
   out_7845595727812382242[0] = 0;
   out_7845595727812382242[1] = 0;
   out_7845595727812382242[2] = 0;
   out_7845595727812382242[3] = 1;
   out_7845595727812382242[4] = 0;
   out_7845595727812382242[5] = 0;
   out_7845595727812382242[6] = 0;
   out_7845595727812382242[7] = 0;
   out_7845595727812382242[8] = 0;
}
void h_29(double *state, double *unused, double *out_3003800208068720058) {
   out_3003800208068720058[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5160601071697565147) {
   out_5160601071697565147[0] = 0;
   out_5160601071697565147[1] = 1;
   out_5160601071697565147[2] = 0;
   out_5160601071697565147[3] = 0;
   out_5160601071697565147[4] = 0;
   out_5160601071697565147[5] = 0;
   out_5160601071697565147[6] = 0;
   out_5160601071697565147[7] = 0;
   out_5160601071697565147[8] = 0;
}
void h_28(double *state, double *unused, double *out_8831125581517408559) {
   out_8831125581517408559[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8203743984942455895) {
   out_8203743984942455895[0] = 1;
   out_8203743984942455895[1] = 0;
   out_8203743984942455895[2] = 0;
   out_8203743984942455895[3] = 0;
   out_8203743984942455895[4] = 0;
   out_8203743984942455895[5] = 0;
   out_8203743984942455895[6] = 0;
   out_8203743984942455895[7] = 0;
   out_8203743984942455895[8] = 0;
}
void h_31(double *state, double *unused, double *out_3543634591797153580) {
   out_3543634591797153580[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5889867278082937958) {
   out_5889867278082937958[0] = 0;
   out_5889867278082937958[1] = 0;
   out_5889867278082937958[2] = 0;
   out_5889867278082937958[3] = 0;
   out_5889867278082937958[4] = 0;
   out_5889867278082937958[5] = 0;
   out_5889867278082937958[6] = 0;
   out_5889867278082937958[7] = 0;
   out_5889867278082937958[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3320151325291654064) {
  err_fun(nom_x, delta_x, out_3320151325291654064);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_72833510668247370) {
  inv_err_fun(nom_x, true_x, out_72833510668247370);
}
void car_H_mod_fun(double *state, double *out_3394334531591336849) {
  H_mod_fun(state, out_3394334531591336849);
}
void car_f_fun(double *state, double dt, double *out_3570144551362009411) {
  f_fun(state,  dt, out_3570144551362009411);
}
void car_F_fun(double *state, double dt, double *out_7630318943039441180) {
  F_fun(state,  dt, out_7630318943039441180);
}
void car_h_25(double *state, double *unused, double *out_5635322587846147937) {
  h_25(state, unused, out_5635322587846147937);
}
void car_H_25(double *state, double *unused, double *out_8189165374519205958) {
  H_25(state, unused, out_8189165374519205958);
}
void car_h_24(double *state, double *unused, double *out_7940305620139466066) {
  h_24(state, unused, out_7940305620139466066);
}
void car_H_24(double *state, double *unused, double *out_8084929100184846092) {
  H_24(state, unused, out_8084929100184846092);
}
void car_h_30(double *state, double *unused, double *out_6040586259513052743) {
  h_30(state, unused, out_6040586259513052743);
}
void car_H_30(double *state, double *unused, double *out_5670832416011957331) {
  H_30(state, unused, out_5670832416011957331);
}
void car_h_26(double *state, double *unused, double *out_1038912991852207098) {
  h_26(state, unused, out_1038912991852207098);
}
void car_H_26(double *state, double *unused, double *out_6516075380316289434) {
  H_26(state, unused, out_6516075380316289434);
}
void car_h_27(double *state, double *unused, double *out_7407283234808898) {
  h_27(state, unused, out_7407283234808898);
}
void car_H_27(double *state, double *unused, double *out_7845595727812382242) {
  H_27(state, unused, out_7845595727812382242);
}
void car_h_29(double *state, double *unused, double *out_3003800208068720058) {
  h_29(state, unused, out_3003800208068720058);
}
void car_H_29(double *state, double *unused, double *out_5160601071697565147) {
  H_29(state, unused, out_5160601071697565147);
}
void car_h_28(double *state, double *unused, double *out_8831125581517408559) {
  h_28(state, unused, out_8831125581517408559);
}
void car_H_28(double *state, double *unused, double *out_8203743984942455895) {
  H_28(state, unused, out_8203743984942455895);
}
void car_h_31(double *state, double *unused, double *out_3543634591797153580) {
  h_31(state, unused, out_3543634591797153580);
}
void car_H_31(double *state, double *unused, double *out_5889867278082937958) {
  H_31(state, unused, out_5889867278082937958);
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
