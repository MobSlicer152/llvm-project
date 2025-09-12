//= RISCVWinCOFFObjectWriter.cpp - RISCV Windows COFF Object Writer C++ =//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===---------------------------------------------------------------------===//

#include "MCTargetDesc/RISCVFixupKinds.h"
#include "MCTargetDesc/RISCVMCAsmInfo.h"
#include "RISCVMCTargetDesc.h"
#include "llvm/ADT/Twine.h"
#include "llvm/BinaryFormat/COFF.h"
#include "llvm/MC/MCAsmBackend.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCExpr.h"
#include "llvm/MC/MCFixup.h"
#include "llvm/MC/MCObjectWriter.h"
#include "llvm/MC/MCValue.h"
#include "llvm/MC/MCWinCOFFObjectWriter.h"
#include "llvm/Support/Casting.h"
#include "llvm/Support/ErrorHandling.h"
#include <cassert>


using namespace llvm;

namespace {

class RISCVWinCOFFObjectWriter : public MCWinCOFFObjectTargetWriter {
public:
  RISCVWinCOFFObjectWriter(const Triple &TheTriple)
      : MCWinCOFFObjectTargetWriter(COFF::IMAGE_FILE_MACHINE_RISCV64) {}

  ~RISCVWinCOFFObjectWriter() override = default;

  unsigned getRelocType(MCContext &Ctx, const MCValue &Target,
                        const MCFixup &Fixup, bool IsCrossSection,
                        const MCAsmBackend &MAB) const override;

  bool recordRelocation(const MCFixup &) const override;
};

} // end anonymous namespace

unsigned RISCVWinCOFFObjectWriter::getRelocType(MCContext &Ctx,
                                                const MCValue &Target,
                                                const MCFixup &Fixup,
                                                bool IsCrossSection,
                                                const MCAsmBackend &MAB) const {
  unsigned FixupKind = Fixup.getKind();
  bool PCRel = Fixup.isPCRel();
  if (IsCrossSection) {
    // IMAGE_REL_RISCV_REL64 does not exist. We treat FK_Data_8 as FK_PCRel_4 so
    // that .xword a-b can lower to IMAGE_REL_RISCV_REL32. This allows generic
    // instrumentation to not bother with the COFF limitation. A negative value
    // needs attention.
    if (PCRel || (FixupKind != FK_Data_4 && FixupKind != FK_Data_8)) {
      Ctx.reportError(Fixup.getLoc(), "Cannot represent this expression");
      return COFF::IMAGE_REL_RISCV_ADDR32;
    }
    FixupKind = FK_Data_4;
    PCRel = true;
  }

  auto Spec = Target.getSpecifier();
  const MCExpr *Expr = Fixup.getValue();

  switch (FixupKind) {
  default: {
    if (auto *RV64E = dyn_cast<MCSpecifierExpr>(Expr)) {
      Ctx.reportError(Fixup.getLoc(),
                      "relocation specifier " +
                          RISCV::getSpecifierName(RV64E->getSpecifier()) +
                          " unsupported on COFF targets");
    } else {
      MCFixupKindInfo Info = MAB.getFixupKindInfo(Fixup.getKind());
      Ctx.reportError(Fixup.getLoc(), Twine("relocation type ") + Info.Name +
                                          " unsupported on COFF targets");
    }
    return COFF::IMAGE_REL_RISCV_ABSOLUTE; // Dummy return value
  }

  case FK_Data_4:
    if (PCRel)
      return COFF::IMAGE_REL_RISCV_REL32;
    switch (Spec) {
    default:
      return COFF::IMAGE_REL_RISCV_ADDR32;
    case MCSymbolRefExpr::VK_COFF_IMGREL32:
      return COFF::IMAGE_REL_RISCV_ADDR32NB;
    }

  case FK_Data_8:
    return COFF::IMAGE_REL_RISCV_ADDR64;

  case RISCV::fixup_riscv_hi20:
    return COFF::IMAGE_REL_RISCV_HIGH20;
  case RISCV::fixup_riscv_lo12_i:
    return COFF::IMAGE_REL_RISCV_LOW12_I;
  case RISCV::fixup_riscv_lo12_s:
    return COFF::IMAGE_REL_RISCV_LOW12_S;
  }
}

bool RISCVWinCOFFObjectWriter::recordRelocation(const MCFixup &Fixup) const {
  return true;
}

std::unique_ptr<MCObjectTargetWriter>
llvm::createRISCVWinCOFFObjectWriter(const Triple &TheTriple) {
  return std::make_unique<RISCVWinCOFFObjectWriter>(TheTriple);
}
