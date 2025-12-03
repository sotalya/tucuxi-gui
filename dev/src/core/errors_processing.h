/* 
 * Tucuxi - Tucuxi-gui software. 
 * This software is able to perform prediction of drug concentration in blood 
 * and to propose dosage adaptations.
 * It has been developed by HEIG-VD, in close collaboration with CHUV. 
 * Copyright (C) 2024 HEIG-VD, maintained by Yann Thoma  <yann.thoma@heig-vd.ch>
 * 
 * This program is free software: you can redistribute it and/or modify 
 * it under the terms of the GNU Affero General Public License as 
 * published by the Free Software Foundation, either version 3 of the 
 * License, or any later version. 
 * 
 * This program is distributed in the hope that it will be useful, 
 * but WITHOUT ANY WARRANTY; without even the implied warranty of 
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the 
 * GNU Affero General Public License for more details. 
 * 
 * You should have received a copy of the GNU Affero General Public License 
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */


#ifndef PROCESSINGERRORS
#define PROCESSINGERRORS

#include "core/utils/logging.h"

namespace Tucuxi {
namespace processing {

EZERROR(PROCESSING, NOEZERROR, "There is no error.")
EZERROR(PROCESSING, FAILEDVALIDDOSAGES, "Failed to get valid doses.")
EZERROR(PROCESSING, FAILEDVALIDIVALS, "Failed to get valid intervals.")
EZERROR(PROCESSING, FAILEDVALIDINFS, "Failed to get valid infusions.")
EZERROR(PROCESSING, FAILEDTARGETS, "Failed to get targets.")
EZERROR(PROCESSING, NOPERCENTILES, "Percentiles method did not calculate percentiles correctly.")
EZERROR(PROCESSING, PERCENTILESERROR, "No values set to percentiles.")
EZERROR(PROCESSING, FAILEDSCRIPT, "Failed to evaluate the script.")
} // namespace processing
} // namespace Tucuxi
#endif // PROCESSINGERRORS
