// GENERATED: unit initialisation in Free Pascal order
#include "SysUtils.h"
#include "GPHost.h"
#include "TPCompat.h"
#include "PcSpk.h"
#include "AuxF.h"
#include "ptcgraph.h"
#include "StrF.h"
#include "Keyboard.h"
#include "Mouse.h"
#include "UtilExt.h"
#include "PVCRALG.h"
#include "TCombat.h"
#include "Dos.h"
#include "ConfigIO.h"
#include "NuGame.h"
#include "MsgWin.h"
#include "PHDiplo.h"
#include "Manager.h"
#include "PortWin.h"
#include "UtilFmt.h"
#include "ccFileUtil.h"
#include "Hullfunc.h"
#include "MsgRead.h"
#include "Scores.h"
#include "Report.h"
#include "RST_TRN.h"
#include "SVGA.h"
#include "VPAInit.h"
#include "Ini.h"
#include "VPA4.h"
#include "VPA3.h"
#include "ExtFeat.h"
#include "HullHelp.h"
#include "Building.h"
#include "VCS.h"
#include "Simul.h"
#include "Plansim.h"
#include "VPA2.h"
#include "VPACC.h"
#include "PHostM.h"
#include "Messages.h"
#include "Config.h"
#include "VPAData.h"
#include "VHLP.h"
#include "Screen.h"
#include "VPAExit.h"
#include "ScrSaver.h"
#include "Details.h"
#include "VPA.h"
namespace GodPlanet { namespace vpa {
void reset_all() {
  uSysUtils::reset_();
  uGPHost::reset_();
  uTPCompat::reset_();
  uPcSpk::reset_();
  uAuxF::reset_();
  uptcgraph::reset_();
  uStrF::reset_();
  uKeyboard::reset_();
  uMouse::reset_();
  uUtilExt::reset_();
  uPVCRALG::reset_();
  uTCombat::reset_();
  uDos::reset_();
  uConfigIO::reset_();
  uNuGame::reset_();
  uMsgWin::reset_();
  uPHDiplo::reset_();
  uManager::reset_();
  uPortWin::reset_();
  uUtilFmt::reset_();
  uccFileUtil::reset_();
  uHullfunc::reset_();
  uMsgRead::reset_();
  uScores::reset_();
  uReport::reset_();
  uRST_TRN::reset_();
  uSVGA::reset_();
  uVPAInit::reset_();
  uIni::reset_();
  uVPA4::reset_();
  uVPA3::reset_();
  uExtFeat::reset_();
  uHullHelp::reset_();
  uBuilding::reset_();
  uVCS::reset_();
  uSimul::reset_();
  uPlansim::reset_();
  uVPA2::reset_();
  uVPACC::reset_();
  uPHostM::reset_();
  uMessages::reset_();
  uConfig::reset_();
  uVPAData::reset_();
  uVHLP::reset_();
  uScreen::reset_();
  uVPAExit::reset_();
  uScrSaver::reset_();
  uDetails::reset_();
  uVPA::reset_();
}
void run_all() {
  uSysUtils::init_();
  uGPHost::init_();
  uTPCompat::init_();
  uPcSpk::init_();
  uAuxF::init_();
  uptcgraph::init_();
  uStrF::init_();
  uKeyboard::init_();
  uMouse::init_();
  uUtilExt::init_();
  uPVCRALG::init_();
  uTCombat::init_();
  uDos::init_();
  uConfigIO::init_();
  uNuGame::init_();
  uMsgWin::init_();
  uPHDiplo::init_();
  uManager::init_();
  uPortWin::init_();
  uUtilFmt::init_();
  uccFileUtil::init_();
  uHullfunc::init_();
  uMsgRead::init_();
  uScores::init_();
  uReport::init_();
  uRST_TRN::init_();
  uSVGA::init_();
  uVPAInit::init_();
  uIni::init_();
  uVPA4::init_();
  uVPA3::init_();
  uExtFeat::init_();
  uHullHelp::init_();
  uBuilding::init_();
  uVCS::init_();
  uSimul::init_();
  uPlansim::init_();
  uVPA2::init_();
  uVPACC::init_();
  uPHostM::init_();
  uMessages::init_();
  uConfig::init_();
  uVPAData::init_();
  uVHLP::init_();
  uScreen::init_();
  uVPAExit::init_();
  uScrSaver::init_();
  uDetails::init_();
  uVPA::init_();
}
void fini_all() {
  uVPA::fini_();
  uDetails::fini_();
  uScrSaver::fini_();
  uVPAExit::fini_();
  uScreen::fini_();
  uVHLP::fini_();
  uVPAData::fini_();
  uConfig::fini_();
  uMessages::fini_();
  uPHostM::fini_();
  uVPACC::fini_();
  uVPA2::fini_();
  uPlansim::fini_();
  uSimul::fini_();
  uVCS::fini_();
  uBuilding::fini_();
  uHullHelp::fini_();
  uExtFeat::fini_();
  uVPA3::fini_();
  uVPA4::fini_();
  uIni::fini_();
  uVPAInit::fini_();
  uSVGA::fini_();
  uRST_TRN::fini_();
  uReport::fini_();
  uScores::fini_();
  uMsgRead::fini_();
  uHullfunc::fini_();
  uccFileUtil::fini_();
  uUtilFmt::fini_();
  uPortWin::fini_();
  uManager::fini_();
  uPHDiplo::fini_();
  uMsgWin::fini_();
  uNuGame::fini_();
  uConfigIO::fini_();
  uDos::fini_();
  uTCombat::fini_();
  uPVCRALG::fini_();
  uUtilExt::fini_();
  uMouse::fini_();
  uKeyboard::fini_();
  uStrF::fini_();
  uptcgraph::fini_();
  uAuxF::fini_();
  uPcSpk::fini_();
  uTPCompat::fini_();
  uGPHost::fini_();
  uSysUtils::fini_();
}
}}
