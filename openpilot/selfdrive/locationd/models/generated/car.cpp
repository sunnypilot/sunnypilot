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
void err_fun(double *nom_x, double *delta_x, double *out_7744637332522295148) {
   out_7744637332522295148[0] = delta_x[0] + nom_x[0];
   out_7744637332522295148[1] = delta_x[1] + nom_x[1];
   out_7744637332522295148[2] = delta_x[2] + nom_x[2];
   out_7744637332522295148[3] = delta_x[3] + nom_x[3];
   out_7744637332522295148[4] = delta_x[4] + nom_x[4];
   out_7744637332522295148[5] = delta_x[5] + nom_x[5];
   out_7744637332522295148[6] = delta_x[6] + nom_x[6];
   out_7744637332522295148[7] = delta_x[7] + nom_x[7];
   out_7744637332522295148[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4494041687391884129) {
   out_4494041687391884129[0] = -nom_x[0] + true_x[0];
   out_4494041687391884129[1] = -nom_x[1] + true_x[1];
   out_4494041687391884129[2] = -nom_x[2] + true_x[2];
   out_4494041687391884129[3] = -nom_x[3] + true_x[3];
   out_4494041687391884129[4] = -nom_x[4] + true_x[4];
   out_4494041687391884129[5] = -nom_x[5] + true_x[5];
   out_4494041687391884129[6] = -nom_x[6] + true_x[6];
   out_4494041687391884129[7] = -nom_x[7] + true_x[7];
   out_4494041687391884129[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2534438335499198948) {
   out_2534438335499198948[0] = 1.0;
   out_2534438335499198948[1] = 0.0;
   out_2534438335499198948[2] = 0.0;
   out_2534438335499198948[3] = 0.0;
   out_2534438335499198948[4] = 0.0;
   out_2534438335499198948[5] = 0.0;
   out_2534438335499198948[6] = 0.0;
   out_2534438335499198948[7] = 0.0;
   out_2534438335499198948[8] = 0.0;
   out_2534438335499198948[9] = 0.0;
   out_2534438335499198948[10] = 1.0;
   out_2534438335499198948[11] = 0.0;
   out_2534438335499198948[12] = 0.0;
   out_2534438335499198948[13] = 0.0;
   out_2534438335499198948[14] = 0.0;
   out_2534438335499198948[15] = 0.0;
   out_2534438335499198948[16] = 0.0;
   out_2534438335499198948[17] = 0.0;
   out_2534438335499198948[18] = 0.0;
   out_2534438335499198948[19] = 0.0;
   out_2534438335499198948[20] = 1.0;
   out_2534438335499198948[21] = 0.0;
   out_2534438335499198948[22] = 0.0;
   out_2534438335499198948[23] = 0.0;
   out_2534438335499198948[24] = 0.0;
   out_2534438335499198948[25] = 0.0;
   out_2534438335499198948[26] = 0.0;
   out_2534438335499198948[27] = 0.0;
   out_2534438335499198948[28] = 0.0;
   out_2534438335499198948[29] = 0.0;
   out_2534438335499198948[30] = 1.0;
   out_2534438335499198948[31] = 0.0;
   out_2534438335499198948[32] = 0.0;
   out_2534438335499198948[33] = 0.0;
   out_2534438335499198948[34] = 0.0;
   out_2534438335499198948[35] = 0.0;
   out_2534438335499198948[36] = 0.0;
   out_2534438335499198948[37] = 0.0;
   out_2534438335499198948[38] = 0.0;
   out_2534438335499198948[39] = 0.0;
   out_2534438335499198948[40] = 1.0;
   out_2534438335499198948[41] = 0.0;
   out_2534438335499198948[42] = 0.0;
   out_2534438335499198948[43] = 0.0;
   out_2534438335499198948[44] = 0.0;
   out_2534438335499198948[45] = 0.0;
   out_2534438335499198948[46] = 0.0;
   out_2534438335499198948[47] = 0.0;
   out_2534438335499198948[48] = 0.0;
   out_2534438335499198948[49] = 0.0;
   out_2534438335499198948[50] = 1.0;
   out_2534438335499198948[51] = 0.0;
   out_2534438335499198948[52] = 0.0;
   out_2534438335499198948[53] = 0.0;
   out_2534438335499198948[54] = 0.0;
   out_2534438335499198948[55] = 0.0;
   out_2534438335499198948[56] = 0.0;
   out_2534438335499198948[57] = 0.0;
   out_2534438335499198948[58] = 0.0;
   out_2534438335499198948[59] = 0.0;
   out_2534438335499198948[60] = 1.0;
   out_2534438335499198948[61] = 0.0;
   out_2534438335499198948[62] = 0.0;
   out_2534438335499198948[63] = 0.0;
   out_2534438335499198948[64] = 0.0;
   out_2534438335499198948[65] = 0.0;
   out_2534438335499198948[66] = 0.0;
   out_2534438335499198948[67] = 0.0;
   out_2534438335499198948[68] = 0.0;
   out_2534438335499198948[69] = 0.0;
   out_2534438335499198948[70] = 1.0;
   out_2534438335499198948[71] = 0.0;
   out_2534438335499198948[72] = 0.0;
   out_2534438335499198948[73] = 0.0;
   out_2534438335499198948[74] = 0.0;
   out_2534438335499198948[75] = 0.0;
   out_2534438335499198948[76] = 0.0;
   out_2534438335499198948[77] = 0.0;
   out_2534438335499198948[78] = 0.0;
   out_2534438335499198948[79] = 0.0;
   out_2534438335499198948[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6046503444434089148) {
   out_6046503444434089148[0] = state[0];
   out_6046503444434089148[1] = state[1];
   out_6046503444434089148[2] = state[2];
   out_6046503444434089148[3] = state[3];
   out_6046503444434089148[4] = state[4];
   out_6046503444434089148[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6046503444434089148[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6046503444434089148[7] = state[7];
   out_6046503444434089148[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7689423767028455802) {
   out_7689423767028455802[0] = 1;
   out_7689423767028455802[1] = 0;
   out_7689423767028455802[2] = 0;
   out_7689423767028455802[3] = 0;
   out_7689423767028455802[4] = 0;
   out_7689423767028455802[5] = 0;
   out_7689423767028455802[6] = 0;
   out_7689423767028455802[7] = 0;
   out_7689423767028455802[8] = 0;
   out_7689423767028455802[9] = 0;
   out_7689423767028455802[10] = 1;
   out_7689423767028455802[11] = 0;
   out_7689423767028455802[12] = 0;
   out_7689423767028455802[13] = 0;
   out_7689423767028455802[14] = 0;
   out_7689423767028455802[15] = 0;
   out_7689423767028455802[16] = 0;
   out_7689423767028455802[17] = 0;
   out_7689423767028455802[18] = 0;
   out_7689423767028455802[19] = 0;
   out_7689423767028455802[20] = 1;
   out_7689423767028455802[21] = 0;
   out_7689423767028455802[22] = 0;
   out_7689423767028455802[23] = 0;
   out_7689423767028455802[24] = 0;
   out_7689423767028455802[25] = 0;
   out_7689423767028455802[26] = 0;
   out_7689423767028455802[27] = 0;
   out_7689423767028455802[28] = 0;
   out_7689423767028455802[29] = 0;
   out_7689423767028455802[30] = 1;
   out_7689423767028455802[31] = 0;
   out_7689423767028455802[32] = 0;
   out_7689423767028455802[33] = 0;
   out_7689423767028455802[34] = 0;
   out_7689423767028455802[35] = 0;
   out_7689423767028455802[36] = 0;
   out_7689423767028455802[37] = 0;
   out_7689423767028455802[38] = 0;
   out_7689423767028455802[39] = 0;
   out_7689423767028455802[40] = 1;
   out_7689423767028455802[41] = 0;
   out_7689423767028455802[42] = 0;
   out_7689423767028455802[43] = 0;
   out_7689423767028455802[44] = 0;
   out_7689423767028455802[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7689423767028455802[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7689423767028455802[47] = -dt*stiffness_front*state[0]/state[1];
   out_7689423767028455802[48] = -dt*stiffness_front*state[0]/state[1];
   out_7689423767028455802[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7689423767028455802[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7689423767028455802[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7689423767028455802[52] = dt*stiffness_front*state[0]/state[1];
   out_7689423767028455802[53] = -9.8100000000000005*dt;
   out_7689423767028455802[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7689423767028455802[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7689423767028455802[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7689423767028455802[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7689423767028455802[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7689423767028455802[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7689423767028455802[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7689423767028455802[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7689423767028455802[62] = 0;
   out_7689423767028455802[63] = 0;
   out_7689423767028455802[64] = 0;
   out_7689423767028455802[65] = 0;
   out_7689423767028455802[66] = 0;
   out_7689423767028455802[67] = 0;
   out_7689423767028455802[68] = 0;
   out_7689423767028455802[69] = 0;
   out_7689423767028455802[70] = 1;
   out_7689423767028455802[71] = 0;
   out_7689423767028455802[72] = 0;
   out_7689423767028455802[73] = 0;
   out_7689423767028455802[74] = 0;
   out_7689423767028455802[75] = 0;
   out_7689423767028455802[76] = 0;
   out_7689423767028455802[77] = 0;
   out_7689423767028455802[78] = 0;
   out_7689423767028455802[79] = 0;
   out_7689423767028455802[80] = 1;
}
void h_25(double *state, double *unused, double *out_1454404769073361716) {
   out_1454404769073361716[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7990967705236492863) {
   out_7990967705236492863[0] = 0;
   out_7990967705236492863[1] = 0;
   out_7990967705236492863[2] = 0;
   out_7990967705236492863[3] = 0;
   out_7990967705236492863[4] = 0;
   out_7990967705236492863[5] = 0;
   out_7990967705236492863[6] = 1;
   out_7990967705236492863[7] = 0;
   out_7990967705236492863[8] = 0;
}
void h_24(double *state, double *unused, double *out_6162550029991064352) {
   out_6162550029991064352[0] = state[4];
   out_6162550029991064352[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4433042106434169727) {
   out_4433042106434169727[0] = 0;
   out_4433042106434169727[1] = 0;
   out_4433042106434169727[2] = 0;
   out_4433042106434169727[3] = 0;
   out_4433042106434169727[4] = 1;
   out_4433042106434169727[5] = 0;
   out_4433042106434169727[6] = 0;
   out_4433042106434169727[7] = 0;
   out_4433042106434169727[8] = 0;
   out_4433042106434169727[9] = 0;
   out_4433042106434169727[10] = 0;
   out_4433042106434169727[11] = 0;
   out_4433042106434169727[12] = 0;
   out_4433042106434169727[13] = 0;
   out_4433042106434169727[14] = 1;
   out_4433042106434169727[15] = 0;
   out_4433042106434169727[16] = 0;
   out_4433042106434169727[17] = 0;
}
void h_30(double *state, double *unused, double *out_5091854297327384066) {
   out_5091854297327384066[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5928080038345450555) {
   out_5928080038345450555[0] = 0;
   out_5928080038345450555[1] = 0;
   out_5928080038345450555[2] = 0;
   out_5928080038345450555[3] = 0;
   out_5928080038345450555[4] = 1;
   out_5928080038345450555[5] = 0;
   out_5928080038345450555[6] = 0;
   out_5928080038345450555[7] = 0;
   out_5928080038345450555[8] = 0;
}
void h_26(double *state, double *unused, double *out_3625982622541308260) {
   out_3625982622541308260[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6714273049599002529) {
   out_6714273049599002529[0] = 0;
   out_6714273049599002529[1] = 0;
   out_6714273049599002529[2] = 0;
   out_6714273049599002529[3] = 0;
   out_6714273049599002529[4] = 0;
   out_6714273049599002529[5] = 0;
   out_6714273049599002529[6] = 0;
   out_6714273049599002529[7] = 1;
   out_6714273049599002529[8] = 0;
}
void h_27(double *state, double *unused, double *out_286660967997219979) {
   out_286660967997219979[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3753316726545025644) {
   out_3753316726545025644[0] = 0;
   out_3753316726545025644[1] = 0;
   out_3753316726545025644[2] = 0;
   out_3753316726545025644[3] = 1;
   out_3753316726545025644[4] = 0;
   out_3753316726545025644[5] = 0;
   out_3753316726545025644[6] = 0;
   out_3753316726545025644[7] = 0;
   out_3753316726545025644[8] = 0;
}
void h_29(double *state, double *unused, double *out_8353216508721321905) {
   out_8353216508721321905[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6438311382659842739) {
   out_6438311382659842739[0] = 0;
   out_6438311382659842739[1] = 1;
   out_6438311382659842739[2] = 0;
   out_6438311382659842739[3] = 0;
   out_6438311382659842739[4] = 0;
   out_6438311382659842739[5] = 0;
   out_6438311382659842739[6] = 0;
   out_6438311382659842739[7] = 0;
   out_6438311382659842739[8] = 0;
}
void h_28(double *state, double *unused, double *out_2525891135272633404) {
   out_2525891135272633404[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1355912365590312165) {
   out_1355912365590312165[0] = 1;
   out_1355912365590312165[1] = 0;
   out_1355912365590312165[2] = 0;
   out_1355912365590312165[3] = 0;
   out_1355912365590312165[4] = 0;
   out_1355912365590312165[5] = 0;
   out_1355912365590312165[6] = 0;
   out_1355912365590312165[7] = 0;
   out_1355912365590312165[8] = 0;
}
void h_31(double *state, double *unused, double *out_1179210706788855827) {
   out_1179210706788855827[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6088064947365651053) {
   out_6088064947365651053[0] = 0;
   out_6088064947365651053[1] = 0;
   out_6088064947365651053[2] = 0;
   out_6088064947365651053[3] = 0;
   out_6088064947365651053[4] = 0;
   out_6088064947365651053[5] = 0;
   out_6088064947365651053[6] = 0;
   out_6088064947365651053[7] = 0;
   out_6088064947365651053[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7744637332522295148) {
  err_fun(nom_x, delta_x, out_7744637332522295148);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4494041687391884129) {
  inv_err_fun(nom_x, true_x, out_4494041687391884129);
}
void car_H_mod_fun(double *state, double *out_2534438335499198948) {
  H_mod_fun(state, out_2534438335499198948);
}
void car_f_fun(double *state, double dt, double *out_6046503444434089148) {
  f_fun(state,  dt, out_6046503444434089148);
}
void car_F_fun(double *state, double dt, double *out_7689423767028455802) {
  F_fun(state,  dt, out_7689423767028455802);
}
void car_h_25(double *state, double *unused, double *out_1454404769073361716) {
  h_25(state, unused, out_1454404769073361716);
}
void car_H_25(double *state, double *unused, double *out_7990967705236492863) {
  H_25(state, unused, out_7990967705236492863);
}
void car_h_24(double *state, double *unused, double *out_6162550029991064352) {
  h_24(state, unused, out_6162550029991064352);
}
void car_H_24(double *state, double *unused, double *out_4433042106434169727) {
  H_24(state, unused, out_4433042106434169727);
}
void car_h_30(double *state, double *unused, double *out_5091854297327384066) {
  h_30(state, unused, out_5091854297327384066);
}
void car_H_30(double *state, double *unused, double *out_5928080038345450555) {
  H_30(state, unused, out_5928080038345450555);
}
void car_h_26(double *state, double *unused, double *out_3625982622541308260) {
  h_26(state, unused, out_3625982622541308260);
}
void car_H_26(double *state, double *unused, double *out_6714273049599002529) {
  H_26(state, unused, out_6714273049599002529);
}
void car_h_27(double *state, double *unused, double *out_286660967997219979) {
  h_27(state, unused, out_286660967997219979);
}
void car_H_27(double *state, double *unused, double *out_3753316726545025644) {
  H_27(state, unused, out_3753316726545025644);
}
void car_h_29(double *state, double *unused, double *out_8353216508721321905) {
  h_29(state, unused, out_8353216508721321905);
}
void car_H_29(double *state, double *unused, double *out_6438311382659842739) {
  H_29(state, unused, out_6438311382659842739);
}
void car_h_28(double *state, double *unused, double *out_2525891135272633404) {
  h_28(state, unused, out_2525891135272633404);
}
void car_H_28(double *state, double *unused, double *out_1355912365590312165) {
  H_28(state, unused, out_1355912365590312165);
}
void car_h_31(double *state, double *unused, double *out_1179210706788855827) {
  h_31(state, unused, out_1179210706788855827);
}
void car_H_31(double *state, double *unused, double *out_6088064947365651053) {
  H_31(state, unused, out_6088064947365651053);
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
