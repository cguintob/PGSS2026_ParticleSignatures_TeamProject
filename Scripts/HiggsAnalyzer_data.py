# This script processes files containing data events.

import FWCore.ParameterSet.Config as cms
from RecoMuon.TrackingTools.MuonServiceProxy_cff import *
import FWCore.PythonUtilities.LumiList as LumiList
import FWCore.ParameterSet.Types as CfgTypes
process = cms.Process("Demo")

# ===========================================================================
# ===========================================================================

'''These lines of code generate logging messages, so the user knows where the
command is in its output.'''
process.load("FWCore.MessageLogger.MessageLogger_cfi")
process.MessageLogger.cerr.threshold = "INFO"
process.MessageLogger.categories.append("Demo")
process.MessageLogger.cerr.INFO = cms.untracked.PSet(limit = cms.untracked.int32(-1))
process.options = cms.untracked.PSet( wantSummary = cms.untracked.bool(True) )

# ===========================================================================
# ===========================================================================

'''Modify the maximum number of events to be processed here! In a true run, all
events would be processed (max_no_events = -1), but for the purposes of this
exercise, we will run a smaller subset of events.'''
max_no_events = 9000
process.maxEvents = cms.untracked.PSet(input = cms.untracked.int32(max_no_events))

# ===========================================================================
# ===========================================================================

'''We need to apply a JSON file that contains collision information. For each
year, there is a new JSON file. Place the appropriate one here! Make sure to
include the directory path of the file.'''
goodJSON = "/code/CMSSW_5_3_32/src/Demo/DemoAnalyzer/datasets/Cert_160404-180252_7TeV_ReRecoNov08_Collisions11_JSON.txt"

# These are the luminosities, contained in the JSON file.
myLumis = LumiList.LumiList(filename = goodJSON).getCMSSWString().split(",")

# ===========================================================================
# ===========================================================================

'''Now, we define what files we want to use for our analysis. The files are
contained within a "file index." Each dataset contains at least one file
index with files to be used (see Canvas). Choose the one you want to use,
make sure the appropriate JSON file is used, and put the file here.'''
import FWCore.Utilities.FileUtils as FileUtils

file_index = "/code/CMSSW_5_3_32/src/Demo/DemoAnalyzer/datasets/CMS_Run2011A_DoubleMu_AOD_12Oct2013-v1_10000_file_index.txt"
files_data = FileUtils.loadListFromFile(file_index)
process.source = cms.Source("PoolSource", fileNames = cms.untracked.vstring(*files_data))

# ===========================================================================
# ===========================================================================

# These lines apply the JSON file.
process.source.lumisToProcess = CfgTypes.untracked(CfgTypes.VLuminosityBlockRange())
process.source.lumisToProcess.extend(myLumis)

'''These lines define the number of events to be skipped. For now, let's not
skip any.'''
no_events_skipped = 0
process.source.skipEvents = cms.untracked.uint32(no_events_skipped)

# ===========================================================================
# ===========================================================================

# This is where all the magic happens!
process.demo = cms.EDAnalyzer("HiggsDemoAnalyzer")

# ===========================================================================
# ===========================================================================

'''This is where the file will be saved once the analysis is complete. Name the
file something that corresponds to the dataset used.'''
file_output = "CMS_Run2011A_DoubleMu_AOD_12Oct2013-v1_10000_file_output.root"
process.TFileService = cms.Service("TFileService", fileName = cms.string(file_output))

process.p = cms.Path(process.demo)
