//===-- RISCVWinCOFFStreamer.h - WinCOFF Streamer for RISCV -*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file implements WinCOFF streamer information for the RISCV backend.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_RISCV_MCTARGETDESC_RISCVWINCOFFSTREAMER_H
#define LLVM_LIB_TARGET_RISCV_MCTARGETDESC_RISCVWINCOFFSTREAMER_H

#include "RISCVTargetStreamer.h"
#include "llvm/MC/MCWinCOFFStreamer.h"

namespace llvm {

MCStreamer *
createRISCVWinCOFFStreamer(MCContext &Context,
                             std::unique_ptr<MCAsmBackend> &&TAB,
                             std::unique_ptr<MCObjectWriter> &&OW,
                             std::unique_ptr<MCCodeEmitter> &&Emitter);
} // end llvm namespace

#endif
