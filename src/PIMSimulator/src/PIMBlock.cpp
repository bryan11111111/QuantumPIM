/***************************************************************************************************
 * Copyright (C) 2021 Samsung Electronics Co. LTD
 *
 * This software is a property of Samsung Electronics.
 * No part of this software, either material or conceptual may be copied or distributed,
 * transmitted, transcribed, stored in a retrieval system, or translated into any human
 * or computer language in any form by any means,electronic, mechanical, manual or otherwise,
 * or disclosed to third parties without the express written permission of Samsung Electronics.
 * (Use of the Software is restricted to non-commercial, personal or academic, research purpose
 * only)
 **************************************************************************************************/

#include "FP16.h"
#include "PIMBlock.h"

#include <sstream>
#include <string>

#include "PrintMacros.h"
#include "SystemConfiguration.h"
#include "half.h"

using namespace DRAMSim;

void PIMBlock::add(BurstType& dstBst, BurstType& src0Bst, BurstType& src1Bst)
{
    if (pimPrecision_ == FP16)
    {
        for (int i = 0; i < 16; i++)
        {
            dstBst.fp16Data_[i] = src0Bst.fp16Data_[i] + src1Bst.fp16Data_[i];
        }
    }
    else if (pimPrecision_ == FP32)
    {
        for (int i = 0; i < 8; i++)
        {
            dstBst.fp32Data_[i] = src0Bst.fp32Data_[i] + src1Bst.fp32Data_[i];
        }
    }
    else
        dstBst = src0Bst + src1Bst;
}

void PIMBlock::mul(BurstType& dstBst, BurstType& src0Bst, BurstType& src1Bst)
{
    if (pimPrecision_ == FP16)
    {
        for (int i = 0; i < 16; i++)
        {
            dstBst.fp16Data_[i] = src0Bst.fp16Data_[i] * src1Bst.fp16Data_[i];
        }
    }
    else if (pimPrecision_ == FP32)
    {
        for (int i = 0; i < 8; i++)
        {
            dstBst.fp32Data_[i] = src0Bst.fp32Data_[i] * src1Bst.fp32Data_[i];
        }
    }
    else
        dstBst = src0Bst * src1Bst;
}

void PIMBlock::mac(BurstType& dstBst, BurstType& src0Bst, BurstType& src1Bst)
{
    if (pimPrecision_ == FP16)
    {
        for (int i = 0; i < 16; i++)
        {
            dstBst.fp16Data_[i] = src0Bst.fp16Data_[i] * src1Bst.fp16Data_[i] + dstBst.fp16Data_[i];
        }

        DEBUG("MAC " << src0Bst.hexToStr2() << "*+" << src1Bst.hexToStr2() << ""
                     << dstBst.hexToStr2());
    }
    else if (pimPrecision_ == FP32)
    {
        for (int i = 0; i < 8; i++)
        {
            dstBst.fp32Data_[i] = src0Bst.fp32Data_[i] * src1Bst.fp32Data_[i] + dstBst.fp32Data_[i];
        }
    }
    else
        dstBst = src0Bst * src1Bst + dstBst;
}

void PIMBlock::mad(BurstType& dstBst, BurstType& src0Bst, BurstType& src1Bst, BurstType& src2Bst)
{
    if (pimPrecision_ == FP16)
    {
        for (int i = 0; i < 16; i++)
        {
            dstBst.fp16Data_[i] =
                src0Bst.fp16Data_[i] * src1Bst.fp16Data_[i] + src2Bst.fp16Data_[i];
        }
    }
    else if (pimPrecision_ == FP32)
    {
        for (int i = 0; i < 8; i++)
        {
            dstBst.fp32Data_[i] =
                src0Bst.fp32Data_[i] * src1Bst.fp32Data_[i] + src2Bst.fp32Data_[i];
        }
    }
    else
        dstBst = src0Bst * src1Bst + src2Bst;
}

// implementation of HADAMARD (H-GATE)
float iroot2 = 0.7071067812; // [1 / sqrt(2)]. multipliaction often faster than division
void PIMBlock::hmd(BurstType& src0Bst, BurstType& src1Bst) {
    if (pimPrecision_ == FP16) {
        for (int i = 0; i < 16; i++) {
            fp16 src0BstCpy = src0Bst.fp16Data_[i];
            src0Bst.fp16Data_[i] = (src0Bst.fp16Data_[i] + src1Bst.fp16Data_[i]) * iroot2;
            src1Bst.fp16Data_[i] = (src0BstCpy - src1Bst.fp16Data_[i]) * iroot2;
        }
    } else if (pimPrecision_ == FP32) {
        for (int i = 0; i < 8; i++) {
            float src0BstCpy = src0Bst.fp32Data_[i];
            src0Bst.fp32Data_[i] = (src0Bst.fp32Data_[i] + src1Bst.fp32Data_[i]) * iroot2;
            src1Bst.fp32Data_[i] = (src0BstCpy - src1Bst.fp32Data_[i]) * iroot2;
        }
    } else {
        // take src0Bst --> a, src1Bst --> b (of qubit [a / b])
        // apply hadamard gate (1/root(2))[1, 1 / 1, -1] to [a / b]
        // after algebra, you get a = (a + b) / root(2), and b = (a - b) / root(2) for amplitudes

        BurstType src0BstCpy = src0Bst;
        src0Bst = (src0Bst + src1Bst) * iroot2;
        src1Bst = (src0BstCpy - src1Bst) * iroot2;
    }
}

std::string PIMBlock::print()
{
    stringstream ss;
    ss << "[SRF]" << srf.binToStr() << endl;
    for (int i = 0; i < 8; i++) ss << "[GRF_A][" << i << "]" << grfA[i].fp16ToStr() << endl;
    for (int i = 0; i < 8; i++) ss << "[GRF_B][" << i << "]" << grfB[i].fp16ToStr() << endl;
    ss << "[M_OUT]" << mOut.binToStr() << endl;
    ss << "[A_OUT]" << aOut.binToStr() << endl;

    return ss.str();
}
