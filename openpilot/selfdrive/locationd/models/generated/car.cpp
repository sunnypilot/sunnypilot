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
void err_fun(double *nom_x, double *delta_x, double *out_2130475307025503778) {
   out_2130475307025503778[0] = delta_x[0] + nom_x[0];
   out_2130475307025503778[1] = delta_x[1] + nom_x[1];
   out_2130475307025503778[2] = delta_x[2] + nom_x[2];
   out_2130475307025503778[3] = delta_x[3] + nom_x[3];
   out_2130475307025503778[4] = delta_x[4] + nom_x[4];
   out_2130475307025503778[5] = delta_x[5] + nom_x[5];
   out_2130475307025503778[6] = delta_x[6] + nom_x[6];
   out_2130475307025503778[7] = delta_x[7] + nom_x[7];
   out_2130475307025503778[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4636456124112858645) {
   out_4636456124112858645[0] = -nom_x[0] + true_x[0];
   out_4636456124112858645[1] = -nom_x[1] + true_x[1];
   out_4636456124112858645[2] = -nom_x[2] + true_x[2];
   out_4636456124112858645[3] = -nom_x[3] + true_x[3];
   out_4636456124112858645[4] = -nom_x[4] + true_x[4];
   out_4636456124112858645[5] = -nom_x[5] + true_x[5];
   out_4636456124112858645[6] = -nom_x[6] + true_x[6];
   out_4636456124112858645[7] = -nom_x[7] + true_x[7];
   out_4636456124112858645[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4322069741890701861) {
   out_4322069741890701861[0] = 1.0;
   out_4322069741890701861[1] = 0.0;
   out_4322069741890701861[2] = 0.0;
   out_4322069741890701861[3] = 0.0;
   out_4322069741890701861[4] = 0.0;
   out_4322069741890701861[5] = 0.0;
   out_4322069741890701861[6] = 0.0;
   out_4322069741890701861[7] = 0.0;
   out_4322069741890701861[8] = 0.0;
   out_4322069741890701861[9] = 0.0;
   out_4322069741890701861[10] = 1.0;
   out_4322069741890701861[11] = 0.0;
   out_4322069741890701861[12] = 0.0;
   out_4322069741890701861[13] = 0.0;
   out_4322069741890701861[14] = 0.0;
   out_4322069741890701861[15] = 0.0;
   out_4322069741890701861[16] = 0.0;
   out_4322069741890701861[17] = 0.0;
   out_4322069741890701861[18] = 0.0;
   out_4322069741890701861[19] = 0.0;
   out_4322069741890701861[20] = 1.0;
   out_4322069741890701861[21] = 0.0;
   out_4322069741890701861[22] = 0.0;
   out_4322069741890701861[23] = 0.0;
   out_4322069741890701861[24] = 0.0;
   out_4322069741890701861[25] = 0.0;
   out_4322069741890701861[26] = 0.0;
   out_4322069741890701861[27] = 0.0;
   out_4322069741890701861[28] = 0.0;
   out_4322069741890701861[29] = 0.0;
   out_4322069741890701861[30] = 1.0;
   out_4322069741890701861[31] = 0.0;
   out_4322069741890701861[32] = 0.0;
   out_4322069741890701861[33] = 0.0;
   out_4322069741890701861[34] = 0.0;
   out_4322069741890701861[35] = 0.0;
   out_4322069741890701861[36] = 0.0;
   out_4322069741890701861[37] = 0.0;
   out_4322069741890701861[38] = 0.0;
   out_4322069741890701861[39] = 0.0;
   out_4322069741890701861[40] = 1.0;
   out_4322069741890701861[41] = 0.0;
   out_4322069741890701861[42] = 0.0;
   out_4322069741890701861[43] = 0.0;
   out_4322069741890701861[44] = 0.0;
   out_4322069741890701861[45] = 0.0;
   out_4322069741890701861[46] = 0.0;
   out_4322069741890701861[47] = 0.0;
   out_4322069741890701861[48] = 0.0;
   out_4322069741890701861[49] = 0.0;
   out_4322069741890701861[50] = 1.0;
   out_4322069741890701861[51] = 0.0;
   out_4322069741890701861[52] = 0.0;
   out_4322069741890701861[53] = 0.0;
   out_4322069741890701861[54] = 0.0;
   out_4322069741890701861[55] = 0.0;
   out_4322069741890701861[56] = 0.0;
   out_4322069741890701861[57] = 0.0;
   out_4322069741890701861[58] = 0.0;
   out_4322069741890701861[59] = 0.0;
   out_4322069741890701861[60] = 1.0;
   out_4322069741890701861[61] = 0.0;
   out_4322069741890701861[62] = 0.0;
   out_4322069741890701861[63] = 0.0;
   out_4322069741890701861[64] = 0.0;
   out_4322069741890701861[65] = 0.0;
   out_4322069741890701861[66] = 0.0;
   out_4322069741890701861[67] = 0.0;
   out_4322069741890701861[68] = 0.0;
   out_4322069741890701861[69] = 0.0;
   out_4322069741890701861[70] = 1.0;
   out_4322069741890701861[71] = 0.0;
   out_4322069741890701861[72] = 0.0;
   out_4322069741890701861[73] = 0.0;
   out_4322069741890701861[74] = 0.0;
   out_4322069741890701861[75] = 0.0;
   out_4322069741890701861[76] = 0.0;
   out_4322069741890701861[77] = 0.0;
   out_4322069741890701861[78] = 0.0;
   out_4322069741890701861[79] = 0.0;
   out_4322069741890701861[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2262680886360235348) {
   out_2262680886360235348[0] = state[0];
   out_2262680886360235348[1] = state[1];
   out_2262680886360235348[2] = state[2];
   out_2262680886360235348[3] = state[3];
   out_2262680886360235348[4] = state[4];
   out_2262680886360235348[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2262680886360235348[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2262680886360235348[7] = state[7];
   out_2262680886360235348[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1740093629327896020) {
   out_1740093629327896020[0] = 1;
   out_1740093629327896020[1] = 0;
   out_1740093629327896020[2] = 0;
   out_1740093629327896020[3] = 0;
   out_1740093629327896020[4] = 0;
   out_1740093629327896020[5] = 0;
   out_1740093629327896020[6] = 0;
   out_1740093629327896020[7] = 0;
   out_1740093629327896020[8] = 0;
   out_1740093629327896020[9] = 0;
   out_1740093629327896020[10] = 1;
   out_1740093629327896020[11] = 0;
   out_1740093629327896020[12] = 0;
   out_1740093629327896020[13] = 0;
   out_1740093629327896020[14] = 0;
   out_1740093629327896020[15] = 0;
   out_1740093629327896020[16] = 0;
   out_1740093629327896020[17] = 0;
   out_1740093629327896020[18] = 0;
   out_1740093629327896020[19] = 0;
   out_1740093629327896020[20] = 1;
   out_1740093629327896020[21] = 0;
   out_1740093629327896020[22] = 0;
   out_1740093629327896020[23] = 0;
   out_1740093629327896020[24] = 0;
   out_1740093629327896020[25] = 0;
   out_1740093629327896020[26] = 0;
   out_1740093629327896020[27] = 0;
   out_1740093629327896020[28] = 0;
   out_1740093629327896020[29] = 0;
   out_1740093629327896020[30] = 1;
   out_1740093629327896020[31] = 0;
   out_1740093629327896020[32] = 0;
   out_1740093629327896020[33] = 0;
   out_1740093629327896020[34] = 0;
   out_1740093629327896020[35] = 0;
   out_1740093629327896020[36] = 0;
   out_1740093629327896020[37] = 0;
   out_1740093629327896020[38] = 0;
   out_1740093629327896020[39] = 0;
   out_1740093629327896020[40] = 1;
   out_1740093629327896020[41] = 0;
   out_1740093629327896020[42] = 0;
   out_1740093629327896020[43] = 0;
   out_1740093629327896020[44] = 0;
   out_1740093629327896020[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_1740093629327896020[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_1740093629327896020[47] = -dt*stiffness_front*state[0]/state[1];
   out_1740093629327896020[48] = -dt*stiffness_front*state[0]/state[1];
   out_1740093629327896020[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_1740093629327896020[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_1740093629327896020[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_1740093629327896020[52] = dt*stiffness_front*state[0]/state[1];
   out_1740093629327896020[53] = -9.8100000000000005*dt;
   out_1740093629327896020[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1740093629327896020[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1740093629327896020[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1740093629327896020[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1740093629327896020[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1740093629327896020[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1740093629327896020[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1740093629327896020[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1740093629327896020[62] = 0;
   out_1740093629327896020[63] = 0;
   out_1740093629327896020[64] = 0;
   out_1740093629327896020[65] = 0;
   out_1740093629327896020[66] = 0;
   out_1740093629327896020[67] = 0;
   out_1740093629327896020[68] = 0;
   out_1740093629327896020[69] = 0;
   out_1740093629327896020[70] = 1;
   out_1740093629327896020[71] = 0;
   out_1740093629327896020[72] = 0;
   out_1740093629327896020[73] = 0;
   out_1740093629327896020[74] = 0;
   out_1740093629327896020[75] = 0;
   out_1740093629327896020[76] = 0;
   out_1740093629327896020[77] = 0;
   out_1740093629327896020[78] = 0;
   out_1740093629327896020[79] = 0;
   out_1740093629327896020[80] = 1;
}
void h_25(double *state, double *unused, double *out_1857246078560287295) {
   out_1857246078560287295[0] = state[6];
}
void H_25(double *state, double *unused, double *out_842735403175873516) {
   out_842735403175873516[0] = 0;
   out_842735403175873516[1] = 0;
   out_842735403175873516[2] = 0;
   out_842735403175873516[3] = 0;
   out_842735403175873516[4] = 0;
   out_842735403175873516[5] = 0;
   out_842735403175873516[6] = 1;
   out_842735403175873516[7] = 0;
   out_842735403175873516[8] = 0;
}
void h_24(double *state, double *unused, double *out_7651906514971319293) {
   out_7651906514971319293[0] = state[4];
   out_7651906514971319293[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7043768083027034942) {
   out_7043768083027034942[0] = 0;
   out_7043768083027034942[1] = 0;
   out_7043768083027034942[2] = 0;
   out_7043768083027034942[3] = 0;
   out_7043768083027034942[4] = 1;
   out_7043768083027034942[5] = 0;
   out_7043768083027034942[6] = 0;
   out_7043768083027034942[7] = 0;
   out_7043768083027034942[8] = 0;
   out_7043768083027034942[9] = 0;
   out_7043768083027034942[10] = 0;
   out_7043768083027034942[11] = 0;
   out_7043768083027034942[12] = 0;
   out_7043768083027034942[13] = 0;
   out_7043768083027034942[14] = 1;
   out_7043768083027034942[15] = 0;
   out_7043768083027034942[16] = 0;
   out_7043768083027034942[17] = 0;
}
void h_30(double *state, double *unused, double *out_8628081304910638231) {
   out_8628081304910638231[0] = state[4];
}
void H_30(double *state, double *unused, double *out_972074350319113586) {
   out_972074350319113586[0] = 0;
   out_972074350319113586[1] = 0;
   out_972074350319113586[2] = 0;
   out_972074350319113586[3] = 0;
   out_972074350319113586[4] = 1;
   out_972074350319113586[5] = 0;
   out_972074350319113586[6] = 0;
   out_972074350319113586[7] = 0;
   out_972074350319113586[8] = 0;
}
void h_26(double *state, double *unused, double *out_4673772705683265848) {
   out_4673772705683265848[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4584238722049929740) {
   out_4584238722049929740[0] = 0;
   out_4584238722049929740[1] = 0;
   out_4584238722049929740[2] = 0;
   out_4584238722049929740[3] = 0;
   out_4584238722049929740[4] = 0;
   out_4584238722049929740[5] = 0;
   out_4584238722049929740[6] = 0;
   out_4584238722049929740[7] = 1;
   out_4584238722049929740[8] = 0;
}
void h_27(double *state, double *unused, double *out_850663469688399873) {
   out_850663469688399873[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3146837662119538497) {
   out_3146837662119538497[0] = 0;
   out_3146837662119538497[1] = 0;
   out_3146837662119538497[2] = 0;
   out_3146837662119538497[3] = 1;
   out_3146837662119538497[4] = 0;
   out_3146837662119538497[5] = 0;
   out_3146837662119538497[6] = 0;
   out_3146837662119538497[7] = 0;
   out_3146837662119538497[8] = 0;
}
void h_29(double *state, double *unused, double *out_5920171756661951063) {
   out_5920171756661951063[0] = state[1];
}
void H_29(double *state, double *unused, double *out_461843006004721402) {
   out_461843006004721402[0] = 0;
   out_461843006004721402[1] = 1;
   out_461843006004721402[2] = 0;
   out_461843006004721402[3] = 0;
   out_461843006004721402[4] = 0;
   out_461843006004721402[5] = 0;
   out_461843006004721402[6] = 0;
   out_461843006004721402[7] = 0;
   out_461843006004721402[8] = 0;
}
void h_28(double *state, double *unused, double *out_1453979354364877390) {
   out_1453979354364877390[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1501787265560604849) {
   out_1501787265560604849[0] = 1;
   out_1501787265560604849[1] = 0;
   out_1501787265560604849[2] = 0;
   out_1501787265560604849[3] = 0;
   out_1501787265560604849[4] = 0;
   out_1501787265560604849[5] = 0;
   out_1501787265560604849[6] = 0;
   out_1501787265560604849[7] = 0;
   out_1501787265560604849[8] = 0;
}
void h_31(double *state, double *unused, double *out_8012693274400947424) {
   out_8012693274400947424[0] = state[8];
}
void H_31(double *state, double *unused, double *out_812089441298913088) {
   out_812089441298913088[0] = 0;
   out_812089441298913088[1] = 0;
   out_812089441298913088[2] = 0;
   out_812089441298913088[3] = 0;
   out_812089441298913088[4] = 0;
   out_812089441298913088[5] = 0;
   out_812089441298913088[6] = 0;
   out_812089441298913088[7] = 0;
   out_812089441298913088[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2130475307025503778) {
  err_fun(nom_x, delta_x, out_2130475307025503778);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4636456124112858645) {
  inv_err_fun(nom_x, true_x, out_4636456124112858645);
}
void car_H_mod_fun(double *state, double *out_4322069741890701861) {
  H_mod_fun(state, out_4322069741890701861);
}
void car_f_fun(double *state, double dt, double *out_2262680886360235348) {
  f_fun(state,  dt, out_2262680886360235348);
}
void car_F_fun(double *state, double dt, double *out_1740093629327896020) {
  F_fun(state,  dt, out_1740093629327896020);
}
void car_h_25(double *state, double *unused, double *out_1857246078560287295) {
  h_25(state, unused, out_1857246078560287295);
}
void car_H_25(double *state, double *unused, double *out_842735403175873516) {
  H_25(state, unused, out_842735403175873516);
}
void car_h_24(double *state, double *unused, double *out_7651906514971319293) {
  h_24(state, unused, out_7651906514971319293);
}
void car_H_24(double *state, double *unused, double *out_7043768083027034942) {
  H_24(state, unused, out_7043768083027034942);
}
void car_h_30(double *state, double *unused, double *out_8628081304910638231) {
  h_30(state, unused, out_8628081304910638231);
}
void car_H_30(double *state, double *unused, double *out_972074350319113586) {
  H_30(state, unused, out_972074350319113586);
}
void car_h_26(double *state, double *unused, double *out_4673772705683265848) {
  h_26(state, unused, out_4673772705683265848);
}
void car_H_26(double *state, double *unused, double *out_4584238722049929740) {
  H_26(state, unused, out_4584238722049929740);
}
void car_h_27(double *state, double *unused, double *out_850663469688399873) {
  h_27(state, unused, out_850663469688399873);
}
void car_H_27(double *state, double *unused, double *out_3146837662119538497) {
  H_27(state, unused, out_3146837662119538497);
}
void car_h_29(double *state, double *unused, double *out_5920171756661951063) {
  h_29(state, unused, out_5920171756661951063);
}
void car_H_29(double *state, double *unused, double *out_461843006004721402) {
  H_29(state, unused, out_461843006004721402);
}
void car_h_28(double *state, double *unused, double *out_1453979354364877390) {
  h_28(state, unused, out_1453979354364877390);
}
void car_H_28(double *state, double *unused, double *out_1501787265560604849) {
  H_28(state, unused, out_1501787265560604849);
}
void car_h_31(double *state, double *unused, double *out_8012693274400947424) {
  h_31(state, unused, out_8012693274400947424);
}
void car_H_31(double *state, double *unused, double *out_812089441298913088) {
  H_31(state, unused, out_812089441298913088);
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
