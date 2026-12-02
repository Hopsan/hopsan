#ifndef FMIWRAPPERQ_HPP
#define FMIWRAPPERQ_HPP

#define UNDERSCORE 95
#define UPPERCASE_LOW 65
#define UPPERCASE_HIGH 90
#define LOWERCASE_LOW 97
#define LOWERCASE_HIGH 122
#define NUMBERS_LOW 48
#define NUMBERS_HIGH 57


#include "HopsanEssentials.h"
#include "ComponentEssentials.h"
#include "ComponentUtilities.h"
#include "CoreUtilities/StringUtilities.h"
#include <algorithm>

#include <cvode/cvode.h>
#include <nvector/nvector_serial.h>
#include <sunlinsol/sunlinsol_dense.h>
#include <sunmatrix/sunmatrix_dense.h>

#ifdef USEFMI4C
#include "fmi4c.h"
#include <cstdarg>
#endif

//!
//! @file FMIWrapper.hpp
//! @author Robert Braun <robert.braun@liu.se>
//! @date 2021-01-27
//! @brief Wrapper component for functional mockup units (.fmu)
//!

namespace hopsan {

#ifndef USEFMI4C
class FMIWrapperQ : public ComponentSignal
{
public:
    static Component *Creator()
    {
        return new FMIWrapperQ();
    }

    void configure()
    {

    }

    void reconfigure()
    {

    }

    void initialize()
    {
        stopSimulation("FMIWrapperQ not available: Hopsan is compieled without fmi4c library.");
    }

    void simulateOneTimestep()
    {

    }

    void finalize()
    {

    }

    void deconfigure()
    {

    }
};

#else
void FMIWrapperQ_fmi1Logger(fmi1Component*, fmi1String instanceName, fmi1Status status, fmi1String category, fmi1String message, ...)
{
    HOPSAN_UNUSED(instanceName);
    HOPSAN_UNUSED(status);
    HOPSAN_UNUSED(category);
    va_list args;
    va_start(args, message);
    printf(message, args);
    va_end(args);
}

void FMIWrapperQ_fmi2Logger(fmi2ComponentEnvironment pComponentEnvironment,
                           fmi2String instanceName,
                           fmi2Status status,
                           fmi2String category,
                           fmi2String message,
                           ...)
{
    HOPSAN_UNUSED(instanceName);
    HOPSAN_UNUSED(category);
    hopsan::Component* pComponent = (hopsan::Component*)pComponentEnvironment;
    if (pComponent == NULL) {
        return;
    }
    char buffer[512];
    va_list args;
    va_start(args, message);
    vsnprintf(buffer, 512, message, args);
    va_end(args);

    switch (status) {
    case fmi2OK:
        pComponent->addInfoMessage(buffer);
        break;
    case fmi2Warning:
        pComponent->addWarningMessage(buffer);
        break;
    case fmi2Error:
        pComponent->addErrorMessage(buffer);
        break;
    case fmi2Fatal:
        pComponent->addFatalMessage(buffer);
        break;
    default:
        // Discard
        break;
    }
}

void  FMIWrapperQ_fmi3Logger(fmi3InstanceEnvironment instanceEnvironment,
                           fmi3Status status,
                           fmi3String category,
                           fmi3String message)
{
    HOPSAN_UNUSED(category);

    hopsan::Component* pComponent = (hopsan::Component*)instanceEnvironment;
    if (pComponent == NULL) {
        return;
    }

    switch (status) {
    case fmi3OK:
        pComponent->addInfoMessage(message);
        break;
    case fmi3Warning:
        pComponent->addWarningMessage(message);
        break;
    case fmi3Error:
        pComponent->addErrorMessage(message);
        break;
    case fmi3Fatal:
        pComponent->addFatalMessage(message);
        break;
    default:
        // Discard
        break;
    }
}

void FMIWrapperQ_fmi3IntermediateUpdate(
    fmi3InstanceEnvironment instanceEnvironment,
    fmi3Float64  intermediateUpdateTime,
    fmi3Boolean  intermediateVariableSetRequested,
    fmi3Boolean  intermediateVariableGetAllowed,
    fmi3Boolean  intermediateStepFinished,
    fmi3Boolean  canReturnEarly,
    fmi3Boolean* earlyReturnRequested,
    fmi3Float64* earlyReturnTime)
{
    HOPSAN_UNUSED(instanceEnvironment);
    HOPSAN_UNUSED(intermediateUpdateTime);
    HOPSAN_UNUSED(intermediateVariableSetRequested);
    HOPSAN_UNUSED(intermediateVariableGetAllowed);
    HOPSAN_UNUSED(intermediateStepFinished);
    HOPSAN_UNUSED(canReturnEarly);
    HOPSAN_UNUSED(earlyReturnRequested);
    HOPSAN_UNUSED(earlyReturnTime);

    return; // We have no use for intermediate updates in Hopsan at the moment
}

class FMIWrapperQ : public ComponentQ
{
private:
    HFilePath mFmuPath, mLastFmuPath;

    std::multimap<fmi3ValueReference,double*> mRealOutputs;
    std::multimap<fmi3ValueReference,double*> mIntOutputs;
    std::multimap<fmi3ValueReference,double*> mBoolOutputs;
    std::multimap<fmi3ValueReference,double*> mRealInputs;
    std::multimap<fmi3ValueReference,double*> mIntInputs;
    std::multimap<fmi3ValueReference,double*> mBoolInputs;
    std::map<fmi3ValueReference,double> mRealParameters;
    std::map<fmi3ValueReference,bool> mBoolParameters;
    std::map<fmi3ValueReference,int> mIntParameters;
    std::map<fmi3ValueReference,HString> mStringParameters;

    //FMI3 specific variable maps
    std::multimap<fmi3ValueReference,double*> mFloat64Outputs;
    std::multimap<fmi3ValueReference,double*> mFloat32Outputs;
    std::multimap<fmi3ValueReference,double*> mInt64Outputs;
    std::multimap<fmi3ValueReference,double*> mInt32Outputs;
    std::multimap<fmi3ValueReference,double*> mInt16Outputs;
    std::multimap<fmi3ValueReference,double*> mInt8Outputs;
    std::multimap<fmi3ValueReference,double*> mUInt64Outputs;
    std::multimap<fmi3ValueReference,double*> mUInt32Outputs;
    std::multimap<fmi3ValueReference,double*> mUInt16Outputs;
    std::multimap<fmi3ValueReference,double*> mUInt8Outputs;
    std::multimap<fmi3ValueReference,double*> mFloat64Inputs;
    std::multimap<fmi3ValueReference,double*> mFloat32Inputs;
    std::multimap<fmi3ValueReference,double*> mInt64Inputs;
    std::multimap<fmi3ValueReference,double*> mInt32Inputs;
    std::multimap<fmi3ValueReference,double*> mInt16Inputs;
    std::multimap<fmi3ValueReference,double*> mInt8Inputs;
    std::multimap<fmi3ValueReference,double*> mUInt64Inputs;
    std::multimap<fmi3ValueReference,double*> mUInt32Inputs;
    std::multimap<fmi3ValueReference,double*> mUInt16Inputs;
    std::multimap<fmi3ValueReference,double*> mUInt8Inputs;
    std::map<fmi3ValueReference,double> mFloat64Parameters;
    std::map<fmi3ValueReference,double> mFloat32Parameters;
    std::map<fmi3ValueReference,int> mInt64Parameters;
    std::map<fmi3ValueReference,int> mInt32Parameters;
    std::map<fmi3ValueReference,int> mInt16Parameters;
    std::map<fmi3ValueReference,int> mInt8Parameters;
    std::map<fmi3ValueReference,int> mUInt64Parameters;
    std::map<fmi3ValueReference,int> mUInt32Parameters;
    std::map<fmi3ValueReference,int> mUInt16Parameters;
    std::map<fmi3ValueReference,int> mUInt8Parameters;

    std::vector<Port*> mPorts;
    HString mPortSpecs, mLastPortSpecs;

    fmiVersion_t mFmiVersion;
    fmuHandle *fmu;
    fmi1InstanceHandle *fmi1_instance;
    fmi2InstanceHandle *fmi2_instance;
    fmi3InstanceHandle *fmi3_instance;
    HString mVisibleOutputs;
    double mTolerance = 1e-4;
    bool mLoggingOn = false;
    bool mReinstantiate = false;
    bool mIsInstantiated = false;
    bool mFmi3SupportsCoSimulation = true;
    bool mFmi1ModelExchange = false;

    size_t mNumStates, mNumEventIndicators;
    std::vector<double> mStates;      // states at current time mTime
    std::vector<double> mStatesPrev;  // states at start of the current step
    std::vector<double> mEventIndicators;      // event indicators, current
    std::vector<double> mEventIndicatorsPrev;  // event indicators, previous step
    size_t mMaxNewtonIt = 25;
    double mNewtonTol = 1e-8;
    fmi2EventInfo mEventInfo;

    std::vector<HString> mIntegrationMethods;

    enum class IntegrationMethods { ExplicitEuler, ImplicitEuler, CVODE };
    int mIntegrationMethod = (int)IntegrationMethods::ImplicitEuler;

public:
    static Component *Creator()
    {
        return new FMIWrapperQ();
    }

    void configure()
    {
        addConstant("path", "Path to functional mockup unit (FMU)", mFmuPath);
        addConstant("portspecs", "Port specifications", "", mPortSpecs);
        addConstant("reinstantiate", "Create a new FMU instance for every simulation", "", mReinstantiate, mReinstantiate);
        setReconfigurationParameter("path");
        setReconfigurationParameter("portspecs");

        mIntegrationMethods.push_back("Explicit Euler");
        mIntegrationMethods.push_back("Implicit Euler");
        mIntegrationMethods.push_back("CVODE");

    }

    void reconfigure()
    {
        mLastFmuPath = mFmuPath;
        mLastPortSpecs = mPortSpecs;

        deconfigure(); //Make sure to unload FMU and free memory before loading a new one

        for(size_t i=0; i<mPorts.size(); ++i) {
            removePort(mPorts[i]->getName());
        }
        std::vector<HString> parameters;
        this->getParameterNames(parameters);
        for(size_t i=0; i<parameters.size(); ++i) {
            if(parameters[i] != "path" && parameters[i] != "portspecs" && parameters[i] != "reinstantiate") {
                this->unRegisterParameter(parameters[i]);
            }
        }
        mPorts.clear();
        mVisibleOutputs.clear();
        mRealOutputs.clear();
        mBoolOutputs.clear();
        mIntOutputs.clear();
        mRealInputs.clear();
        mBoolInputs.clear();
        mIntInputs.clear();
        mRealParameters.clear();
        mStringParameters.clear();
        mBoolParameters.clear();
        mIntParameters.clear();
        mFloat64Outputs.clear();
        mFloat32Outputs.clear();
        mInt64Outputs.clear();
        mInt32Outputs.clear();
        mInt16Outputs.clear();
        mInt8Outputs.clear();
        mUInt64Outputs.clear();
        mUInt32Outputs.clear();
        mUInt16Outputs.clear();
        mUInt8Outputs.clear();
        mFloat64Inputs.clear();
        mFloat32Inputs.clear();
        mInt64Inputs.clear();
        mInt32Inputs.clear();
        mInt16Inputs.clear();
        mInt8Inputs.clear();
        mUInt64Inputs.clear();
        mUInt32Inputs.clear();
        mUInt16Inputs.clear();
        mUInt8Inputs.clear();
        mFloat64Parameters.clear();
        mFloat32Parameters.clear();
        mInt64Parameters.clear();
        mInt32Parameters.clear();
        mInt16Parameters.clear();
        mInt8Parameters.clear();
        mUInt64Parameters.clear();
        mUInt32Parameters.clear();
        mUInt16Parameters.clear();
        mUInt8Parameters.clear();

        addInfoMessage("Loading FMU from "+mFmuPath+"...");

        HString fmuName = "fmu_"+to_hstring(rand() % 1000000000);
        addDebugMessage("FMU name: "+fmuName);

        fmu = fmi4c_loadFmu(findFilePath(mFmuPath).c_str(), fmuName.c_str());
        if(fmu == nullptr) {
            addErrorMessage("Failed to load FMU file: "+mFmuPath);
            return;
        }
        mFmiVersion = fmi4c_getFmiVersion(fmu);
        if(mFmiVersion == fmiVersionUnknown) {
            //! @todo Implement FMI 1.0 support
            addErrorMessage("The code only supports FMI version 1, 2 and 3");
            return;
        }

        //Parse powerport specifications
        HVector<HString> usedVariables;
        HVector<HString> ports = mPortSpecs.split(';');
        int portNumber = 1;
        for(size_t i=0; i<ports.size(); ++i) {
            ports[i] = ports[i].replace(" ", "");
            HVector<HString> specs = ports[i].split(',');
            HString nodeType, portName;
            if(specs[0].containes(':')) {
                nodeType = specs[0].split(':')[0];
                portName = specs[0].split(':')[1];
            }
            else {
                nodeType = specs[0];
                portName = "P"+to_hstring(portNumber);
            }

            //Check that node is not empty (parameter not given)
            if(nodeType.empty()) {
                continue;
            }

            //Check that node exists in HopsanCore
            hopsan::HopsanEssentials hopsanCore;
            std::vector<HString> v = hopsanCore.getRegisteredNodeTypes();
            if(std::find(v.begin(), v.end(), nodeType) == v.end()) {
                addErrorMessage("Unsupported node type: "+nodeType);
                return;
            }

            //Check port name
            if(!hopsan::isNameValid(portName)) {
                addErrorMessage("Illegal port name: "+portName);
                return;
            }

            //Create dummy node
            hopsan::Node *pDummyNode = hopsanCore.createNode(nodeType);
            size_t expectedNumberOfVariables = pDummyNode->getDataDescriptions()->size();

            //Check that corrent number of variables is given
            size_t numberOfVariables = specs.size()-1;
            if(numberOfVariables != expectedNumberOfVariables)
            {
                addErrorMessage("Error in port type specification: \""+nodeType+"\" requires "+to_hstring(expectedNumberOfVariables)+" variables.");
                return;
            }

            //Check that all variables exist and are unique
            for(size_t i=0; i<numberOfVariables; ++i) {
                if(usedVariables.contains(specs[i+1])) {
                    addErrorMessage("Variable \""+specs[i+1]+"\" can only be used once in the \"portspecs\" parameter.");
                    return;
                }
                std::vector<HString> portNames = getPortNames();
                if(mFmiVersion == fmiVersion1 && fmi1_getVariableByName(fmu, specs[i+1].c_str()) == nullptr) {
                    addErrorMessage("Variable \""+specs[i+1]+"\" does not exist in FMU.");
                    return;
                }
                else if(mFmiVersion == fmiVersion2 && fmi2_getVariableByName(fmu, specs[i+1].c_str()) == nullptr) {
                    addErrorMessage("Variable \""+specs[i+1]+"\" does not exist in FMU.");
                    return;
                }
                else if(mFmiVersion == fmiVersion3 && fmi3_getVariableByName(fmu, specs[i+1].c_str()) == nullptr) {
                    addErrorMessage("Variable \""+specs[i+1]+"\" does not exist in FMU.");
                    return;
                }

                usedVariables.append(specs[i+1]);
            }

            Port *pPort = addPowerPort(portName, nodeType, "");
            mPorts.push_back(pPort);

            ++portNumber;
        }

        if(mFmiVersion == fmiVersion1) {
            if(fmu == NULL) {
                addErrorMessage("Failed to load FMU file: "+mFmuPath);
                return;
            }

            if(fmi1_defaultToleranceDefined(fmu)) {
                mTolerance = fmi1_getDefaultTolerance(fmu);
            }
            addConstant("tol", "Relative tolerance", "", mTolerance, mTolerance);
            addConstant("loggingOn", "Enable FMU logging", "", mLoggingOn, mLoggingOn);

            //Loop through variables in FMU and generate the lists
            for(int i=0; i<fmi1_getNumberOfVariables(fmu); ++i) {
                addDebugMessage("Testing variable...");
                fmi1VariableHandle* var = fmi1_getVariableByIndex(fmu, i+1);
                const char* name = fmi1_getVariableName(var);
                const char* description = fmi1_getVariableDescription(var);
                if(description == NULL) {
                    description = "";
                }
                fmi1DataType type = fmi1_getVariableDataType(var);
                fmi1Causality causality = fmi1_getVariableCausality(var);
                fmi1Variability variability = fmi1_getVariableVariability(var);
                const char* unit = fmi1_getVariableUnit(var);
                if(unit == NULL) {
                    unit = "";
                }

                addDebugMessage("Causality = "+to_hstring(causality));
                addDebugMessage("Data type = "+to_hstring(type));
                unsigned int vr = (unsigned int)fmi1_getVariableValueReference(var);

                if(variability == fmi1VariabilityParameter && type == fmi1DataTypeString) {
                    addDebugMessage("String parameter: "+HString(name));
                    const char* startValue = fmi1_getVariableStartString(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mStringParameters[vr]);
                }
                else if(variability == fmi1VariabilityParameter && type == fmi1DataTypeBoolean) {
                    addDebugMessage("Boolean parameter: "+HString(name));
                    bool startValue = fmi1_getVariableStartBoolean(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mBoolParameters[vr]);
                }
                else if(variability == fmi1VariabilityParameter && type == fmi1DataTypeInteger) {
                    addDebugMessage("Integer parameter: "+HString(name));
                    int startValue = fmi1_getVariableStartInteger(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mIntParameters[vr]);
                }
                else if(variability == fmi1VariabilityParameter && type == fmi1DataTypeReal) {
                    addDebugMessage("Real parameter: "+HString(name));
                    double startValue = fmi1_getVariableStartReal(var);
                    addDebugMessage("START VALUE: "+to_hstring(startValue));
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mRealParameters[vr]);
                }
                else if(causality == fmi1CausalityInput && type == fmi1DataTypeReal && !usedVariables.contains(name)) {
                    addDebugMessage("Real input: "+HString(name));
                    double startValue = fmi1_getVariableStartReal(var);
                    addDebugMessage("START VALUE: "+to_hstring(startValue));
                    auto it = mRealInputs.insert(std::pair<fmi1ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, "", startValue, &it->second));

                }
                else if(causality == fmi1CausalityInput && type == fmi1DataTypeInteger) {
                    addDebugMessage("Integer input: "+HString(name));
                    double startValue = (double)fmi1_getVariableStartInteger(var);
                    auto it = mIntInputs.insert(std::pair<fmi1ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, "", startValue, &it->second));

                }
                else if(causality == fmi1CausalityInput && type == fmi1DataTypeBoolean) {
                    addDebugMessage("Boolean input: "+HString(name));
                    double startValue = fmi1_getVariableStartBoolean(var) ? 1.0 : 0.0;
                    auto it = mBoolInputs.insert(std::pair<fmi1ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, "", startValue, &it->second));
                }
                else if(causality == fmi1CausalityOutput && type == fmi1DataTypeReal && !usedVariables.contains(name)) {
                    addDebugMessage("Real output: "+HString(name));
                    auto it = mRealOutputs.insert(std::pair<fmi1ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));

                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi1CausalityOutput && (type == fmi1DataTypeInteger)) {
                    addDebugMessage("Integer output: "+HString(name));
                    auto it = mIntOutputs.insert(std::pair<fmi1ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi1CausalityOutput && (type == fmi1DataTypeBoolean)) {
                    addDebugMessage("Boolean output: "+HString(name));
                    auto it = mBoolOutputs.insert(std::pair<fmi1ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi1CausalityInternal && type == fmi1DataTypeReal) {
                    addDebugMessage("Local: "+HString(name));
                    auto it = mRealOutputs.insert(std::pair<fmi1ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));
                }
                else if(causality == fmi1CausalityInternal && type == fmi1DataTypeInteger) {
                    addDebugMessage("Local: "+HString(name));
                    auto it = mIntOutputs.insert(std::pair<fmi1ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));
                }
                else if(causality == fmi1CausalityInternal && type == fmi1DataTypeBoolean) {
                    addDebugMessage("Local: "+HString(name));
                    auto it = mBoolOutputs.insert(std::pair<fmi1ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));
                }
            }
            if(!mVisibleOutputs.empty() && mVisibleOutputs.back() == ',') {
                mVisibleOutputs.erase(mVisibleOutputs.size()-1,1);  //Remove trailing comma
            }
            addConstant("visibleOutputs", "Visible output variables (hidden)", "", mVisibleOutputs, mVisibleOutputs);


            //Instantiate FMU
            if(!mReinstantiate) {
                mFmi1ModelExchange = fmi1_getType(fmu) == fmi1ModelExchange;
                if(mFmi1ModelExchange) {
                    addConditionalConstant("method", "Integration Method", mIntegrationMethods, mIntegrationMethod);

                    addDebugMessage("Calling: fmi1InstantiateModel");
                    fmi1_instance = fmi1_instantiateModel(fmu, FMIWrapperQ_fmi1Logger, calloc, free, mLoggingOn);
                    if(fmi1_instance != NULL) {
                        mNumStates = (size_t)fmi1_getNumberOfContinuousStates(fmu);
                        mNumEventIndicators = (size_t)fmi1_getNumberOfEventIndicators(fmu);
                        mStates.assign(mNumStates, 0.0);
                        mStatesPrev.assign(mNumStates, 0.0);
                        mEventIndicators.assign(mNumEventIndicators, 0.0);
                        mEventIndicatorsPrev.assign(mNumEventIndicators, 0.0);
                    }
                }
                else {
                    addDebugMessage("Calling: fmi1InstantiateSlave");
                    fmi1_instance = fmi1_instantiateSlave(fmu, "application/x-fmu-sharedlibrary", 1000, fmi1False, fmi1False, FMIWrapperQ_fmi1Logger, calloc, free, NULL, mLoggingOn);
                }
                if(fmi1_instance == NULL) {
                    addErrorMessage("Hopsan: fmi1InstantiateSlave() failed!");
                    fmu = NULL;
                    return;
                }
                mIsInstantiated = true;
            }

            if(NULL == fmu) {
                stopSimulation("Failed to instantiate FMU");
                return;
            }

            addInfoMessage("Successfully instantiated FMU");
        }
        else if(mFmiVersion == fmiVersion2) {
            //Instantiate FMU
            if(!mReinstantiate) {
                addDebugMessage("Calling: fmi2Instantiate");
                fmi2Type fmuType = fmi2ModelExchange;
                if(fmi2_getSupportsCoSimulation(fmu)) {
                    fmuType = fmi2CoSimulation;
                    addDebugMessage("FMU type: co-simulation");
                }
                fmi2_instance = fmi2_instantiate(fmu, fmuType, FMIWrapperQ_fmi2Logger, calloc, free, NULL, (fmi2ComponentEnvironment*)this, fmi2False, mLoggingOn);
                if(NULL == fmi2_instance) {
                    stopSimulation("Failed to instantiate FMU");
                    return;
                }

                if(fmuType == fmi2ModelExchange) {
                    mNumStates = (size_t)fmi2_getNumberOfContinuousStates(fmu);
                    mNumEventIndicators = (size_t)fmi2_getNumberOfEventIndicators(fmu);
                    mStates.assign(mNumStates, 0.0);
                    mStatesPrev.assign(mNumStates, 0.0);
                    mEventIndicators.assign(mNumEventIndicators, 0.0);
                    mEventIndicatorsPrev.assign(mNumEventIndicators, 0.0);

                    addConditionalConstant("method", "Integration Method", mIntegrationMethods, mIntegrationMethod);
                }
                mIsInstantiated = true;
            }

            if(fmi2_defaultToleranceDefined(fmu)) {
                mTolerance = fmi2_getDefaultTolerance(fmu);
            }
            addConstant("tol", "Relative tolerance", "", mTolerance, mTolerance);
            addConstant("loggingOn", "Enable FMU logging", "", mLoggingOn, mLoggingOn);

            //Loop through variables in FMU and generate the lists
            for(int i=0; i<fmi2_getNumberOfVariables(fmu); ++i) {
                fmi2VariableHandle* var = fmi2_getVariableByIndex(fmu, i+1);
                const char* name = fmi2_getVariableName(var);
                const char* description = fmi2_getVariableDescription(var);
                if(description == NULL) {
                    description = "";
                }
                fmi2DataType type = fmi2_getVariableDataType(var);
                fmi2Causality causality = fmi2_getVariableCausality(var);
                unsigned int vr = (unsigned int)fmi2_getVariableValueReference(var);
                const char* unit = fmi2_getVariableUnit(var);
                if(unit == NULL) {
                    unit = "";
                }

                if(causality == fmi2CausalityParameter && type == fmi2DataTypeString) {
                    addDebugMessage("String parameter: "+HString(name));
                    const char* startValue = fmi2_getVariableStartString(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mStringParameters[vr]);
                }
                else if(causality == fmi2CausalityParameter && type == fmi2DataTypeBoolean) {
                    addDebugMessage("Boolean parameter: "+HString(name));
                    bool startValue = fmi2_getVariableStartBoolean(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mBoolParameters[vr]);
                }
                else if(causality == fmi2CausalityParameter && type == fmi2DataTypeInteger) {
                    addDebugMessage("Integer parameter: "+HString(name));
                    int startValue = fmi2_getVariableStartInteger(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mIntParameters[vr]);
                }
                else if(causality == fmi2CausalityParameter && type == fmi2DataTypeReal) {
                    addDebugMessage("Real parameter: "+HString(name));
                    double startValue = fmi2_getVariableStartReal(var);
                    addDebugMessage("START VALUE: "+to_hstring(startValue));
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mRealParameters[vr]);
                }
                else if(causality == fmi2CausalityInput && type == fmi2DataTypeReal && !usedVariables.contains(name)) {
                    addDebugMessage("Real input: "+HString(name));
                    double startValue = fmi2_getVariableStartReal(var);
                    addDebugMessage("START VALUE: "+to_hstring(startValue));
                    auto it = mRealInputs.insert(std::pair<fmi2ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, "", startValue, &it->second));
                }
                else if(causality == fmi2CausalityInput && type == fmi2DataTypeInteger) {
                    addDebugMessage("Integer input: "+HString(name));
                    double startValue = (double)fmi2_getVariableStartInteger(var);
                    auto it = mIntInputs.insert(std::pair<fmi2ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, "", startValue, &it->second));
                }
                else if(causality == fmi2CausalityInput && type == fmi2DataTypeBoolean) {
                    addDebugMessage("Boolean input: "+HString(name));
                    double startValue = fmi2_getVariableStartBoolean(var) ? 1.0 : 0.0;
                    auto it = mBoolInputs.insert(std::pair<fmi2ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, "", startValue, &it->second));
                }
                else if(causality == fmi2CausalityOutput && type == fmi2DataTypeReal && !usedVariables.contains(name)) {
                    addDebugMessage("Real output: "+HString(name));
                    auto it = mRealOutputs.insert(std::pair<fmi2ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi2CausalityOutput && (type == fmi2DataTypeInteger)) {
                    addDebugMessage("Integer output: "+HString(name));
                    auto it = mIntOutputs.insert(std::pair<fmi2ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi2CausalityOutput && (type == fmi2DataTypeBoolean)) {
                    addDebugMessage("Boolean output: "+HString(name));
                    auto it = mBoolOutputs.insert(std::pair<fmi2ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi2CausalityLocal && type == fmi2DataTypeReal) {
                    addDebugMessage("Local: "+HString(name));
                    auto it = mRealOutputs.insert(std::pair<fmi2ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));
                }
                else if(causality == fmi2CausalityLocal && type == fmi2DataTypeInteger) {
                    addDebugMessage("Local: "+HString(name));
                    auto it = mIntOutputs.insert(std::pair<fmi2ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));
                }
                else if(causality == fmi2CausalityLocal && type == fmi2DataTypeBoolean) {
                    addDebugMessage("Local: "+HString(name));
                    auto it = mBoolOutputs.insert(std::pair<fmi2ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, "", &it->second));

                }
            }
            if(!mVisibleOutputs.empty() && mVisibleOutputs.back() == ',') {
                mVisibleOutputs.erase(mVisibleOutputs.size()-1,1);  //Remove trailing comma
            }
            addConstant("visibleOutputs", "Visible output variables (hidden)", "", mVisibleOutputs, mVisibleOutputs);



        }
        else {//FMI 3
            if(fmi3_defaultToleranceDefined(fmu)) {
                mTolerance = fmi3_getDefaultTolerance(fmu);
            }
            addConstant("tol", "Relative tolerance", "", mTolerance, mTolerance);
            addConstant("loggingOn", "Enable FMU logging", "", mLoggingOn, mLoggingOn);

            //Loop through variables in FMU and generate the lists
            for(int i=0; i<fmi3_getNumberOfVariables(fmu); ++i) {
                fmi3VariableHandle* var = fmi3_getVariableByIndex(fmu, i+1);
                const char* name = fmi3_getVariableName(var);
                const char* description = fmi3_getVariableDescription(var);
                if(description == NULL) {
                    description = "";
                }
                fmi3DataType type = fmi3_getVariableDataType(var);
                fmi3Causality causality = fmi3_getVariableCausality(var);
                fmi3ValueReference vr = fmi3_getVariableValueReference(var);
                const char* unit = fmi3_getVariableUnit(var);
                if(unit == NULL) {
                    unit = "";
                }

                if(causality == fmi3CausalityParameter && type == fmi3DataTypeString) {
                    addDebugMessage("String parameter: "+HString(name));
                    const char* startValue = fmi3_getVariableStartString(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mStringParameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeBoolean) {
                    addDebugMessage("Boolean parameter: "+HString(name));
                    bool startValue = fmi3_getVariableStartBoolean(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mBoolParameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeInt64) {
                    addDebugMessage("64-bit integer parameter: "+HString(name));
                    int startValue = (int)fmi3_getVariableStartInt64(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mIntParameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeFloat64) {
                    addDebugMessage("64-bit float parameter: "+HString(name));
                    double startValue = (double)fmi3_getVariableStartFloat64(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mFloat64Parameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeFloat32) {
                    addDebugMessage("32-bit float parameter: "+HString(name));
                    double startValue = (double)fmi3_getVariableStartFloat32(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mFloat32Parameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeInt64) {
                    addDebugMessage("64-bit float parameter: "+HString(name));
                    int startValue = (int)fmi3_getVariableStartInt64(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mInt64Parameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeInt32) {
                    addDebugMessage("32-bit float parameter: "+HString(name));
                    int startValue = (int)fmi3_getVariableStartInt32(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mInt32Parameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeInt16) {
                    addDebugMessage("16-bit float parameter: "+HString(name));
                    int startValue = (int)fmi3_getVariableStartInt16(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mInt16Parameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeInt8) {
                    addDebugMessage("8-bit float parameter: "+HString(name));
                    int startValue = (int)fmi3_getVariableStartInt8(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mInt8Parameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeUInt64) {
                    addDebugMessage("64-bit float parameter: "+HString(name));
                    int startValue = (int)fmi3_getVariableStartUInt64(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mUInt64Parameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeUInt32) {
                    addDebugMessage("32-bit float parameter: "+HString(name));
                    int startValue = (int)fmi3_getVariableStartUInt32(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mUInt32Parameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeUInt16) {
                    addDebugMessage("16-bit float parameter: "+HString(name));
                    int startValue = (int)fmi3_getVariableStartUInt16(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mUInt16Parameters[vr]);
                }
                else if(causality == fmi3CausalityParameter && type == fmi3DataTypeUInt8) {
                    addDebugMessage("8-bit float parameter: "+HString(name));
                    int startValue = (int)fmi3_getVariableStartUInt8(var);
                    addConstant(toValidHopsanVarName(name), description, unit, startValue, mUInt8Parameters[vr]);
                }
                else if(causality == fmi3CausalityInput && type == fmi3DataTypeFloat64 && !usedVariables.contains(name)) {
                    addDebugMessage("64-bit float input: "+HString(name));
                    double startValue = fmi3_getVariableStartFloat64(var);
                    auto it = mFloat64Inputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, unit, startValue, &it->second));
                }
                else if(causality == fmi3CausalityInput && type == fmi3DataTypeFloat32 && !usedVariables.contains(name)) {
                    addDebugMessage("32-bit float input: "+HString(name));
                    double startValue = fmi3_getVariableStartFloat32(var);
                    auto it = mFloat32Inputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, unit, startValue, &it->second));
                }
                else if(causality == fmi3CausalityInput && type == fmi3DataTypeInt64) {
                    addDebugMessage("64-bit integer input: "+HString(name));
                    double startValue = (double)fmi3_getVariableStartInt64(var);
                    auto it = mInt64Inputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, unit, startValue, &it->second));
                }
                else if(causality == fmi3CausalityInput && type == fmi3DataTypeInt32) {
                    addDebugMessage("32-bit integer input: "+HString(name));
                    double startValue = (double)fmi3_getVariableStartInt32(var);
                    auto it = mInt32Inputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, unit, startValue, &it->second));
                }
                else if(causality == fmi3CausalityInput && type == fmi3DataTypeInt16) {
                    addDebugMessage("16-bit integer input: "+HString(name));
                    double startValue = (double)fmi3_getVariableStartInt16(var);
                    auto it = mInt16Inputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, unit, startValue, &it->second));
                }
                else if(causality == fmi3CausalityInput && type == fmi3DataTypeInt8) {
                    addDebugMessage("8-bit integer input: "+HString(name));
                    double startValue = (double)fmi3_getVariableStartInt8(var);
                    auto it = mInt8Inputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, unit, startValue, &it->second));
                }
                else if(causality == fmi3CausalityInput && type == fmi3DataTypeUInt64) {
                    addDebugMessage("64-bit unsigned integer input: "+HString(name));
                    double startValue = (double)fmi3_getVariableStartUInt64(var);
                    auto it = mUInt64Inputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, unit, startValue, &it->second));
                }
                else if(causality == fmi3CausalityInput && type == fmi3DataTypeUInt32) {
                    addDebugMessage("32-bit unsigned integer input: "+HString(name));
                    double startValue = (double)fmi3_getVariableStartUInt32(var);
                    auto it = mUInt32Inputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, unit, startValue, &it->second));
                }
                else if(causality == fmi3CausalityInput && type == fmi3DataTypeUInt16) {
                    addDebugMessage("16-bit unsigned integer input: "+HString(name));
                    double startValue = (double)fmi3_getVariableStartUInt16(var);
                    auto it = mUInt16Inputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, unit, startValue, &it->second));
                }
                else if(causality == fmi3CausalityInput && type == fmi3DataTypeUInt8) {
                    addDebugMessage("8-bit unsigned integer input: "+HString(name));
                    double startValue = (double)fmi3_getVariableStartUInt8(var);
                    auto it = mUInt8Inputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, unit, startValue, &it->second));
                }
                else if(causality == fmi3CausalityInput && type == fmi3DataTypeBoolean) {
                    addDebugMessage("Boolean input: "+HString(name));
                    double startValue = fmi3_getVariableStartBoolean(var) ? 1.0 : 0.0;
                    auto it = mBoolInputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addInputVariable(toValidHopsanVarName(name), description, unit, startValue, &it->second));
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeFloat64) {
                    addDebugMessage("64-bit float output: "+HString(name));
                    auto it = mFloat64Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeFloat32) {
                    addDebugMessage("32-bit float output: "+HString(name));
                    auto it = mFloat32Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi3CausalityOutput && (type == fmi3DataTypeInt64)) {
                    addDebugMessage("64-bit integer output: "+HString(name));
                    auto it = mInt64Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi3CausalityOutput && (type == fmi3DataTypeInt32)) {
                    addDebugMessage("32-bit integer output: "+HString(name));
                    auto it = mInt32Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi3CausalityOutput && (type == fmi3DataTypeInt16)) {
                    addDebugMessage("16-bit integer output: "+HString(name));
                    auto it = mInt16Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi3CausalityOutput && (type == fmi3DataTypeInt8)) {
                    addDebugMessage("8-bit integer output: "+HString(name));
                    auto it = mInt8Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi3CausalityOutput && (type == fmi3DataTypeUInt64)) {
                    addDebugMessage("64-bit unsigned integer output: "+HString(name));
                    auto it = mUInt64Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi3CausalityOutput && (type == fmi3DataTypeUInt32)) {
                    addDebugMessage("32-bit unsigned integer output: "+HString(name));
                    auto it = mUInt32Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi3CausalityOutput && (type == fmi3DataTypeUInt16)) {
                    addDebugMessage("16-bit unsigned integer output: "+HString(name));
                    auto it = mUInt16Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi3CausalityOutput && (type == fmi3DataTypeUInt8)) {
                    addDebugMessage("8-bit unsigned integer output: "+HString(name));
                    auto it = mUInt8Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi3CausalityOutput && (type == fmi3DataTypeBoolean)) {
                    addDebugMessage("Boolean output: "+HString(name));
                    auto it = mBoolOutputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                    mVisibleOutputs.append(toValidHopsanVarName(name)+",");
                }
                else if(causality == fmi3CausalityLocal && type == fmi3DataTypeFloat64 && !usedVariables.contains(name)) {
                    addDebugMessage("64-bit float local: "+HString(name));
                    auto it = mFloat64Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                }
                else if(causality == fmi3CausalityLocal && type == fmi3DataTypeFloat32) {
                    addDebugMessage("32-bit float local: "+HString(name));
                    auto it = mFloat32Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                }
                else if(causality == fmi3CausalityLocal && (type == fmi3DataTypeInt64)) {
                    addDebugMessage("64-bit integer local: "+HString(name));
                    auto it = mInt16Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                }
                else if(causality == fmi3CausalityLocal && (type == fmi3DataTypeInt32)) {
                    addDebugMessage("32-bit integer local: "+HString(name));
                    auto it = mInt32Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                }
                else if(causality == fmi3CausalityLocal && (type == fmi3DataTypeInt16)) {
                    addDebugMessage("16-bit integer local: "+HString(name));
                    auto it = mInt16Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                }
                else if(causality == fmi3CausalityLocal && (type == fmi3DataTypeInt8)) {
                    addDebugMessage("8-bit integer local: "+HString(name));
                    auto it = mInt8Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                }
                else if(causality == fmi3CausalityLocal && (type == fmi3DataTypeUInt64)) {
                    addDebugMessage("64-bit unsigned integer local: "+HString(name));
                    auto it = mUInt64Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                }
                else if(causality == fmi3CausalityLocal && (type == fmi3DataTypeUInt32)) {
                    addDebugMessage("32-bit unsigned integer local: "+HString(name));
                    auto it = mUInt32Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                }
                else if(causality == fmi3CausalityLocal && (type == fmi3DataTypeUInt16)) {
                    addDebugMessage("16-bit unsigned integer local: "+HString(name));
                    auto it = mUInt16Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                }
                else if(causality == fmi3CausalityLocal && (type == fmi3DataTypeUInt8)) {
                    addDebugMessage("8-bit unsigned integer local: "+HString(name));
                    auto it = mUInt8Outputs.insert(std::pair<fmi3ValueReference, double*>(vr, new double(0.0)));
                    mPorts.push_back(addOutputVariable(toValidHopsanVarName(name), description, unit, &it->second));
                }

            }
            if(!mVisibleOutputs.empty() && mVisibleOutputs.back() == ',') {
                mVisibleOutputs.erase(mVisibleOutputs.size()-1,1);  //Remove trailing comma
            }
            addConstant("visibleOutputs", "Visible output variables (hidden)", "", mVisibleOutputs, mVisibleOutputs);

            //Instantiate FMU
            if(!mReinstantiate) {
                mFmi3SupportsCoSimulation = fmi3_supportsCoSimulation(fmu);
                if(mFmi3SupportsCoSimulation) {
                    addDebugMessage("Calling: fmi3InstantiateCoSimulation");
                    size_t nRequiredIntermediateVariables = 0;
                    fmi3_instance = fmi3_instantiateCoSimulation(fmu, fmi3False, mLoggingOn, fmi3False, fmi3False, NULL, nRequiredIntermediateVariables, this, FMIWrapperQ_fmi3Logger, FMIWrapperQ_fmi3IntermediateUpdate);
                }
                else if(fmi3_supportsModelExchange(fmu)) {
                    addDebugMessage("Calling: fmi3InstantiateModelExchange");
                    fmi3_instance = fmi3_instantiateModelExchange(fmu, fmi3False, mLoggingOn, this, FMIWrapperQ_fmi3Logger);
                    if(fmi3_instance != NULL) {
                        fmi3_getNumberOfContinuousStates(fmi3_instance, &mNumStates);
                        fmi3_getNumberOfEventIndicators(fmi3_instance, &mNumEventIndicators);
                        mStates.assign(mNumStates, 0.0);
                        mStatesPrev.assign(mNumStates, 0.0);
                        mEventIndicators.assign(mNumEventIndicators, 0.0);
                        mEventIndicatorsPrev.assign(mNumEventIndicators, 0.0);
                        addConditionalConstant("method", "Integration Method", mIntegrationMethods, mIntegrationMethod);
                    }
                }
                if (NULL == fmi3_instance) {
                    stopSimulation("Failed to instantiate FMU");
                    return;
                }
                mIsInstantiated = true;
            }
        }
    }

    void initialize()
    {
        if(mFmiVersion == fmiVersion1) {
            if(fmu == NULL) {
                stopSimulation("No FMU file loaded.");
                return;
            }

            if(!mIsInstantiated) {
                mFmi1ModelExchange = fmi1_getType(fmu) == fmi1ModelExchange;
                if(mFmi1ModelExchange) {
                    addDebugMessage("Calling: fmi1InstantiateModel");
                    fmi1_instance = fmi1_instantiateModel(fmu, FMIWrapperQ_fmi1Logger, calloc, free, mLoggingOn);
                    if(fmi1_instance != NULL) {
                        mNumStates = fmi1_getNumberOfContinuousStates(fmu);
                        mNumEventIndicators = fmi1_getNumberOfEventIndicators(fmu);
                        mStates.assign(mNumStates, 0.0);
                        mStatesPrev.assign(mNumStates, 0.0);
                        mEventIndicators.assign(mNumEventIndicators, 0.0);
                        mEventIndicatorsPrev.assign(mNumEventIndicators, 0.0);
                    }
                }
                else {
                    addDebugMessage("Calling: fmi1InstantiateSlave");
                    fmi1_instance = fmi1_instantiateSlave(fmu, "application/x-fmu-sharedlibrary", 1000, fmi1False, fmi1False, FMIWrapperQ_fmi1Logger, calloc, free, NULL, mLoggingOn);
                }
                if(fmi1_instance == NULL) {
                    addErrorMessage("Hopsan: fmi1InstantiateSlave() failed!");
                    fmu = NULL;
                    return;
                }
                mIsInstantiated = true;
            }

            //Assign node data pointers
            HVector<HString> ports = mPortSpecs.split(';');
            for(size_t i=0; i<ports.size(); ++i) {
                HVector<HString> specs = ports[i].split(',');
                HString nodeType = specs[0];
                Port *pPort = mPorts[i];
                fmi2ValueReference vr;
                Node *pNode = mPorts[i]->getNodePtr();
                for(size_t j=0; j<specs.size()-1; ++j) {
                    fmi1VariableHandle *var = fmi1_getVariableByName(fmu, specs[j+1].c_str());
                    if(nullptr == var) {
                        stopSimulation("Did not find variable named \""+specs[j+1]+", check your port specifications.");
                        return;
                    }
                    vr = (fmi1ValueReference)fmi1_getVariableValueReference(var);
                    if(pNode->getDataDescription(j)->varType == TLMType) {
                        auto range = mRealInputs.equal_range(vr);
                        for (auto it = range.first; it != range.second; ++it) {
                            it->second = getSafeNodeDataPtr(pPort, (int)j);
                        }
                    }
                    else {
                        auto range = mRealOutputs.equal_range(vr);
                        for (auto it = range.first; it != range.second; ++it) {
                            it->second = getSafeNodeDataPtr(pPort, (int)j);
                        }
                    }
                }
            }

            //Loop through output variables and assign start values
            for(int i=0; i<fmi1_getNumberOfVariables(fmu); ++i) {
                fmi1VariableHandle *var = fmi1_getVariableByIndex(fmu,i+1);

                fmi1DataType type = fmi1_getVariableDataType(var);
                fmi1Causality causality = fmi1_getVariableCausality(var);
                fmi1ValueReference vr = (fmi1ValueReference)fmi1_getVariableValueReference(var);

                if(causality == fmi1CausalityOutput && type == fmi1DataTypeReal) {
                    auto range = mRealOutputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi1_getVariableStartReal(var);
                    }
                }
                else if(causality == fmi1CausalityOutput && type == fmi1DataTypeInteger) {
                    auto range = mIntOutputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi1_getVariableStartInteger(var);
                    }
                }
                else if(causality == fmi1CausalityOutput && type == fmi1DataTypeBoolean) {
                    auto range = mBoolOutputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi1_getVariableStartBoolean(var);
                    }
                }
            }

            fmi1Status status;

            for(std::map<fmi1ValueReference,double>::iterator it = mRealParameters.begin(); it != mRealParameters.end(); it++) {
                fmi1Real value = (fmi1Real)it->second;
                status = fmi1_setReal(fmi1_instance, &it->first, 1, &value);
            }
            for(std::map<fmi1ValueReference,HString>::iterator it = mStringParameters.begin(); it != mStringParameters.end(); ++it) {
                fmi1String value = it->second.c_str();
                status = fmi1_setString(fmi1_instance, &it->first, 1, &value);
            }
            for(std::map<fmi1ValueReference,bool>::iterator it = mBoolParameters.begin(); it != mBoolParameters.end(); ++it) {
                fmi1Boolean value = (fmi1Boolean)it->second;
                status = fmi1_setBoolean(fmi1_instance, &it->first, 1, &value);
            }
            for(std::map<fmi1ValueReference,int>::iterator it = mIntParameters.begin(); it != mIntParameters.end(); ++it) {
                fmi1Integer value = (fmi1Integer)it->second;
                status = fmi1_setInteger(fmi1_instance, &it->first, 1, &value);
            }

            //Enter initialization mode
            if(mFmi1ModelExchange) {
                fmi1EventInfo eventInfo = {fmi1False, fmi1False, fmi1False, fmi1False, fmi1False, 0.0};
                addDebugMessage("Calling: fmi1Initialize");
                status = fmi1_initialize(fmi1_instance, fmi1False, mTolerance, &eventInfo);
                if(status == fmi1OK) {
                    fmi1_getContinuousStates(fmi1_instance, mStates.data(), mNumStates);
                    if(mNumEventIndicators > 0) {
                        fmi1_getEventIndicators(fmi1_instance, mEventIndicators.data(), mNumEventIndicators);
                        mEventIndicatorsPrev = mEventIndicators;
                    }
                }
            }
            else {
                addDebugMessage("Calling: fmi1InitializeSlave");
                status = fmi1_initializeSlave(fmi1_instance,mTime,fmi1False,0);
            }
            if(status != fmi1OK) {
                stopSimulation("fmi1InitializeSlave() failed");
                return;
            }
            addDebugMessage("Model initialized!");
        }
        else if(mFmiVersion == fmiVersion2) {
            if(fmu == NULL) {
                stopSimulation("No FMU file loaded.");
                return;
            }

            if(!mIsInstantiated) {
                addDebugMessage("Calling: fmi2Instantiate");
                fmi2_instance = fmi2_instantiate(fmu, fmi2CoSimulation, FMIWrapperQ_fmi2Logger, calloc, free, NULL, (fmi2ComponentEnvironment*)this, fmi2False, mLoggingOn);
                if(fmi2_instance == NULL) {
                    stopSimulation("Failed to instantiate FMU");
                    fmu = NULL;
                    return;
                }
                mIsInstantiated = true;
            }

            //Assign node data pointers
            HVector<HString> ports = mPortSpecs.split(';');
            for(size_t i=0; i<ports.size(); ++i) {
                HVector<HString> specs = ports[i].split(',');
                HString nodeType = specs[0];
                Port *pPort = mPorts[i];
                fmi2ValueReference vr;
                Node *pNode = mPorts[i]->getNodePtr();
                for(size_t j=0; j<specs.size()-1; ++j) {
                    fmi2VariableHandle *var = fmi2_getVariableByName(fmu, specs[j+1].c_str());
                    if(nullptr == var) {
                        stopSimulation("Did not find variable named \""+specs[j+1]+", check your port specifications.");
                        return;
                    }
                    vr = (fmi2ValueReference)fmi2_getVariableValueReference(var);
                    if(pNode->getDataDescription(j)->varType == TLMType) {
                        auto range = mRealInputs.equal_range(vr);
                        if(range.first == range.second) {
                            mRealInputs.emplace(vr, getSafeNodeDataPtr(pPort, (int)j));
                        } else {
                            for (auto it = range.first; it != range.second; ++it) {
                                it->second = getSafeNodeDataPtr(pPort, (int)j);
                            }
                        }
                    }
                    else {
                        auto range = mRealOutputs.equal_range(vr);
                        if(range.first == range.second) {
                            mRealOutputs.emplace(vr, getSafeNodeDataPtr(pPort, (int)j));
                        } else {
                            for (auto it = range.first; it != range.second; ++it) {
                                it->second = getSafeNodeDataPtr(pPort, (int)j);
                            }
                        }
                    }
                }
            }

            //Loop through output variables and assign start values
            for(int i=0; i<fmi2_getNumberOfVariables(fmu); ++i) {
                fmi2VariableHandle *var = fmi2_getVariableByIndex(fmu,i+1);

                fmi2DataType type = fmi2_getVariableDataType(var);
                fmi2Causality causality = fmi2_getVariableCausality(var);
                fmi2ValueReference vr = (fmi2ValueReference)fmi2_getVariableValueReference(var);

                if(causality == fmi2CausalityOutput && type == fmi2DataTypeReal) {
                    auto range = mRealOutputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi2_getVariableStartReal(var);
                    }
                }
                else if(causality == fmi2CausalityOutput && type == fmi2DataTypeInteger) {
                    auto range = mIntOutputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi2_getVariableStartInteger(var);
                    }
                }
                else if(causality == fmi2CausalityOutput && type == fmi2DataTypeBoolean) {
                    auto range = mBoolOutputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi2_getVariableStartBoolean(var);
                    }
                }
            }

            fmi2Status status;

            for(std::map<fmi1ValueReference,double>::iterator it = mRealParameters.begin(); it != mRealParameters.end(); it++) {
                fmi2Real value = (fmi2Real)it->second;
                status = fmi2_setReal(fmi2_instance, &it->first, 1, &value);
            }
            for(std::map<fmi2ValueReference,HString>::iterator it = mStringParameters.begin(); it != mStringParameters.end(); ++it) {
                fmi2String value = it->second.c_str();
                status = fmi2_setString(fmi2_instance, &it->first, 1, &value);
            }
            for(std::map<fmi2ValueReference,bool>::iterator it = mBoolParameters.begin(); it != mBoolParameters.end(); ++it) {
                fmi2Boolean value = (fmi2Boolean)it->second;
                status = fmi2_setBoolean(fmi2_instance, &it->first, 1, &value);
            }
            for(std::map<fmi2ValueReference,int>::iterator it = mIntParameters.begin(); it != mIntParameters.end(); ++it) {
                fmi2Integer value = (fmi2Integer)it->second;
                status = fmi2_setInteger(fmi2_instance, &it->first, 1, &value);
            }

            //Setup experiment
            addDebugMessage("Calling: fmi2SetupExperiment");
            status = fmi2_setupExperiment(fmi2_instance, fmi2True, mTolerance, mTime, fmi2False, 0.0);
            if(status != fmi2OK) {
                stopSimulation("fmi2_setupExperiment() failed");
                return;
            }

            //Enter initialization mode
            addDebugMessage("Calling: fmi2_enterInitializationMode");
            status = fmi2_enterInitializationMode(fmi2_instance);
            if(status != fmi2OK) {
                stopSimulation("fmi2EnterInitializationMode() failed");
                return;
            }

            //Exit initialization mode
            addDebugMessage("Calling: fmi2_exitInitializationMode");
            status = fmi2_exitInitializationMode(fmi2_instance);
            if(status != fmi2OK) {
                stopSimulation("fmi2ExitInitializationMode() failed");
                return;
            }

            if(!fmi2_getSupportsCoSimulation(fmu)) {
                mEventInfo.newDiscreteStatesNeeded = fmi2True;
                while (mEventInfo.newDiscreteStatesNeeded) {
                    fmi2_newDiscreteStates(fmi2_instance, &mEventInfo);
                }
                fmi2_enterContinuousTimeMode(fmi2_instance);
                    fmi2_getContinuousStates(fmi2_instance, mStates.data(), mNumStates);
                if (mNumEventIndicators > 0) {
                    fmi2_getEventIndicators(fmi2_instance, mEventIndicators.data(), mNumEventIndicators);
                    mEventIndicatorsPrev = mEventIndicators;
                }
            }
        }
        else {
            if(fmi3_instance == NULL) {
                stopSimulation("No FMU file loaded.");
                return;
            }

            if(!mIsInstantiated) {
                mFmi3SupportsCoSimulation = fmi3_supportsCoSimulation(fmu);
                if(mFmi3SupportsCoSimulation) {
                    addDebugMessage("Calling: fmi3InstantiateCoSimulation");
                    size_t nRequiredIntermediateVariables = 0;
                    fmi3_instance = fmi3_instantiateCoSimulation(fmu, fmi3False, mLoggingOn, fmi3False, fmi3False, NULL, nRequiredIntermediateVariables, this, FMIWrapperQ_fmi3Logger, FMIWrapperQ_fmi3IntermediateUpdate);
                }
                else if(fmi3_supportsModelExchange(fmu)) {
                    addDebugMessage("Calling: fmi3InstantiateModelExchange");
                    fmi3_instance = fmi3_instantiateModelExchange(fmu, fmi3False, mLoggingOn, this, FMIWrapperQ_fmi3Logger);
                    if(fmi3_instance != NULL) {
                        fmi3_getNumberOfContinuousStates(fmi3_instance, &mNumStates);
                        fmi3_getNumberOfEventIndicators(fmi3_instance, &mNumEventIndicators);
                        mStates.assign(mNumStates, 0.0);
                        mStatesPrev.assign(mNumStates, 0.0);
                        mEventIndicators.assign(mNumEventIndicators, 0.0);
                        mEventIndicatorsPrev.assign(mNumEventIndicators, 0.0);
                    }
                }
                if(fmi3_instance == NULL) {
                    stopSimulation("Failed to instantiate FMU");
                    fmu = NULL;
                    return;
                }
                mIsInstantiated = true;
            }

            HVector<HString> ports = mPortSpecs.split(';');
            for(size_t i=0; i<ports.size(); ++i) {
                HVector<HString> specs = ports[i].split(',');
                HString nodeType = specs[0];
                Port *pPort = mPorts[i];
                fmi2ValueReference vr;
                Node *pNode = mPorts[i]->getNodePtr();
                for(size_t j=0; j<specs.size()-1; ++j) {
                    fmi3VariableHandle *var = fmi3_getVariableByName(fmu, specs[j+1].c_str());
                    if(nullptr == var) {
                        stopSimulation("Did not find variable named \""+specs[j+1]+", check your port specifications.");
                        return;
                    }
                    vr = (fmi3ValueReference)fmi3_getVariableValueReference(var);
                    if(pNode->getDataDescription(j)->varType == TLMType) {
                        auto range = mFloat64Inputs.equal_range(vr);
                        for (auto it = range.first; it != range.second; ++it) {
                            it->second = getSafeNodeDataPtr(pPort, (int)j);
                        }
                    }
                    else {
                        auto range = mFloat64Outputs.equal_range(vr);
                        for (auto it = range.first; it != range.second; ++it) {
                            it->second = getSafeNodeDataPtr(pPort, (int)j);
                        }
                    }
                }
            }

            //Loop through output variables and assign start values
            for(int i=0; i<fmi3_getNumberOfVariables(fmu); ++i) {
                fmi3VariableHandle *var = fmi3_getVariableByIndex(fmu,i+1);

                fmi3DataType type = fmi3_getVariableDataType(var);
                fmi3Causality causality = fmi3_getVariableCausality(var);
                fmi3ValueReference vr = fmi3_getVariableValueReference(var);

                if(causality == fmi3CausalityOutput && type == fmi3DataTypeFloat64) {
                    auto range = mFloat64Outputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi3_getVariableStartFloat64(var);
                    }
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeFloat32) {
                    auto range = mFloat32Outputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi3_getVariableStartFloat32(var);
                    }
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeInt64) {
                    auto range = mInt64Outputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi3_getVariableStartInt64(var);
                    }
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeInt32) {
                    auto range = mInt32Outputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi3_getVariableStartInt32(var);
                    }
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeInt16) {
                    auto range = mInt16Outputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi3_getVariableStartInt16(var);
                    }
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeInt8) {
                    auto range = mInt8Outputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi3_getVariableStartInt8(var);
                    }
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeUInt64) {
                    auto range = mUInt64Outputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi3_getVariableStartUInt64(var);
                    }
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeUInt32) {
                    auto range = mUInt32Outputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi3_getVariableStartUInt32(var);
                    }
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeUInt16) {
                    auto range = mUInt16Outputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi3_getVariableStartUInt16(var);
                    }
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeUInt8) {
                    auto range = mUInt8Outputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi3_getVariableStartUInt8(var);
                    }
                }
                else if(causality == fmi3CausalityOutput && type == fmi3DataTypeBoolean) {
                    auto range = mBoolOutputs.equal_range(vr);
                    for (auto it = range.first; it != range.second; ++it) {
                        (*it->second) = fmi3_getVariableStartBoolean(var);
                    }
                }
            }

            fmi3Status status;

            for(std::map<fmi3ValueReference,double>::iterator it = mFloat64Parameters.begin(); it != mFloat64Parameters.end(); it++) {
                fmi3Float64 value = (fmi3Float64)it->second;
                status = fmi3_setFloat64(fmi3_instance, &it->first, 1, &value, 1);
            }
            for(std::map<fmi3ValueReference,double>::iterator it = mFloat32Parameters.begin(); it != mFloat32Parameters.end(); it++) {
                fmi3Float32 value = (fmi3Float32)it->second;
                status = fmi3_setFloat32(fmi3_instance, &it->first, 1, &value, 1);
            }
            for(std::map<fmi3ValueReference,HString>::iterator it = mStringParameters.begin(); it != mStringParameters.end(); ++it) {
                fmi3String value = it->second.c_str();
                status = fmi3_setString(fmi3_instance, &it->first, 1, &value, 1);
            }
            for(std::map<fmi3ValueReference,bool>::iterator it = mBoolParameters.begin(); it != mBoolParameters.end(); ++it) {
                fmi3Boolean value = it->second ? 1.0 : 0.0;
                status = fmi3_setBoolean(fmi3_instance, &it->first, 1, &value, 1);
            }
            for(std::map<fmi3ValueReference,int>::iterator it = mInt64Parameters.begin(); it != mInt64Parameters.end(); ++it) {
                fmi3Int64 value = (fmi3Int64)it->second;
                status = fmi3_setInt64(fmi3_instance, &it->first, 1, &value, 1);
            }
            for(std::map<fmi3ValueReference,int>::iterator it = mInt32Parameters.begin(); it != mInt32Parameters.end(); ++it) {
                fmi3Int32 value = (fmi3Int32)it->second;
                status = fmi3_setInt32(fmi3_instance, &it->first, 1, &value, 1);
            }
            for(std::map<fmi3ValueReference,int>::iterator it = mInt16Parameters.begin(); it != mInt16Parameters.end(); ++it) {
                fmi3Int16 value = (fmi3Int16)it->second;
                status = fmi3_setInt16(fmi3_instance, &it->first, 1, &value, 1);
            }
            for(std::map<fmi3ValueReference,int>::iterator it = mInt8Parameters.begin(); it != mInt8Parameters.end(); ++it) {
                fmi3Int8 value = (fmi3Int8)it->second;
                status = fmi3_setInt8(fmi3_instance, &it->first, 1, &value, 1);
            }
            for(std::map<fmi3ValueReference,int>::iterator it = mUInt64Parameters.begin(); it != mUInt64Parameters.end(); ++it) {
                fmi3UInt64 value = (fmi3UInt64)it->second;
                status = fmi3_setUInt64(fmi3_instance, &it->first, 1, &value, 1);
            }
            for(std::map<fmi3ValueReference,int>::iterator it = mUInt32Parameters.begin(); it != mUInt32Parameters.end(); ++it) {
                fmi3UInt32 value = (fmi3UInt32)it->second;
                status = fmi3_setUInt32(fmi3_instance, &it->first, 1, &value, 1);
            }
            for(std::map<fmi3ValueReference,int>::iterator it = mUInt16Parameters.begin(); it != mUInt16Parameters.end(); ++it) {
                fmi3UInt16 value = (fmi3UInt16)it->second;
                status = fmi3_setUInt16(fmi3_instance, &it->first, 1, &value, 1);
            }
            for(std::map<fmi3ValueReference,int>::iterator it = mUInt8Parameters.begin(); it != mUInt8Parameters.end(); ++it) {
                fmi3UInt8 value = (fmi3UInt8)it->second;
                status = fmi3_setUInt8(fmi3_instance, &it->first, 1, &value, 1);
            }

            //Enter initialization mode
            double tstop = 10;
            addDebugMessage("Calling: fmi3EnterInitializationMode");
            status = fmi3_enterInitializationMode(fmi3_instance, fmi3False, 0, mTime+mTimestep, fmi3True, tstop);
            if(status != fmi3OK) {
                stopSimulation("fmi3EnterInitializationMode() failed");
                return;
            }

            //Exit initialization mode
            addDebugMessage("Calling: fmi3ExitInitializationMode");
            status = fmi3_exitInitializationMode(fmi3_instance);
            if(status != fmi3OK) {
                stopSimulation("fmi3ExitInitializationMode() failed");
                return;
            }
            if(!mFmi3SupportsCoSimulation) {
                fmi3Boolean discreteStatesNeedUpdate = fmi3True;
                fmi3Boolean terminateSimulation = fmi3False;
                fmi3Boolean nominalsChanged = fmi3False;
                fmi3Boolean statesChanged = fmi3False;
                fmi3Boolean nextEventTimeDefined = fmi3False;
                fmi3Float64 nextEventTime = 0.0;
                while(discreteStatesNeedUpdate) {
                    status = fmi3_updateDiscreteStates(fmi3_instance, &discreteStatesNeedUpdate, &terminateSimulation,
                                                       &nominalsChanged, &statesChanged, &nextEventTimeDefined, &nextEventTime);
                    if(status != fmi3OK || terminateSimulation) {
                        stopSimulation("fmi3UpdateDiscreteStates() failed");
                        return;
                    }
                }
                status = fmi3_enterContinuousTimeMode(fmi3_instance);
                if(status != fmi3OK) {
                    stopSimulation("fmi3EnterContinuousTimeMode() failed");
                    return;
                }
                fmi3_getContinuousStates(fmi3_instance, mStates.data(), mNumStates);
                if(mNumEventIndicators > 0) {
                    fmi3_getEventIndicators(fmi3_instance, mEventIndicators.data(), mNumEventIndicators);
                    mEventIndicatorsPrev = mEventIndicators;
                }
            }
        }
    }

    void simulateOneTimestep()
    {
        if(mFmiVersion == fmiVersion1) {
            if(NULL == fmu) {
                return;
            }

            fmi1Status status;

            //Forward inputs
            std::map<fmi1ValueReference,double*>::iterator it;
            for(it = mRealInputs.begin(); it != mRealInputs.end(); it++) {
                status = fmi1_setReal(fmi1_instance, &it->first, 1, it->second);
            }
            for(it = mIntInputs.begin(); it != mIntInputs.end(); it++) {
                int value = (int)lround(*it->second);
                status = fmi1_setInteger(fmi1_instance, &it->first, 1, &value);
            }
            for(it = mBoolInputs.begin(); it != mBoolInputs.end(); it++) {
                fmi1Boolean value = fmi1Boolean(*it->second);
                status = fmi1_setBoolean(fmi1_instance, &it->first, 1, &value);
            }

            //Take step
            if(mFmi1ModelExchange) {
                mStatesPrev = mStates;
                mEventIndicatorsPrev = mEventIndicators;
                if(!solve(mTime, mTimestep)) {
                    stopSimulation("FMI 1 "+mIntegrationMethods[(size_t)mIntegrationMethod]+" solver failed.");
                    return;
                }
                status = fmi1_setTime(fmi1_instance, mTime);
                status = fmi1_setContinuousStates(fmi1_instance, mStates.data(), mNumStates);
                if(mNumEventIndicators > 0) {
                    status = fmi1_getEventIndicators(fmi1_instance, mEventIndicators.data(), mNumEventIndicators);
                }
                bool stateEvent = false;
                for(size_t i = 0; i < mNumEventIndicators; ++i) {
                    if((mEventIndicators[i] > 0.0) != (mEventIndicatorsPrev[i] > 0.0)) {
                        stateEvent = true;
                        break;
                    }
                }
                fmi1Boolean callEventUpdate = fmi1False;
                status = fmi1_completedIntegratorStep(fmi1_instance, &callEventUpdate);
                if(status != fmi1OK) {
                    stopSimulation("fmi1CompletedIntegratorStep() failed, status = "+to_hstring(status));
                    return;
                }
                if(stateEvent || callEventUpdate) {
                    fmi1EventInfo eventInfo = {fmi1True, fmi1False, fmi1False, fmi1False, fmi1False, 0.0};
                    size_t iterations = 0;
                    do {
                        status = fmi1_eventUpdate(fmi1_instance, fmi1False, &eventInfo);
                        if(status != fmi1OK || eventInfo.terminateSimulation) {
                            stopSimulation("fmi1EventUpdate() failed, status = "+to_hstring(status));
                            return;
                        }
                        if(++iterations > 100) {
                            stopSimulation("FMI 1 event iteration reached maximum number of iterations.");
                            return;
                        }
                    } while(!eventInfo.iterationConverged);
                    fmi1_getContinuousStates(fmi1_instance, mStates.data(), mNumStates);
                    if(mNumEventIndicators > 0) {
                        fmi1_getEventIndicators(fmi1_instance, mEventIndicators.data(), mNumEventIndicators);
                    }
                }
                mEventIndicatorsPrev = mEventIndicators;
            }
            else {
                status = fmi1_doStep(fmi1_instance, mTime-mTimestep, mTimestep, fmi1True);
                if (status != fmi1OK) {
                    stopSimulation("fmi1DoStep() failed, status = "+to_hstring(status));
                    return;
                }
            }

            //Forward outputs
            for(it = mRealOutputs.begin(); it != mRealOutputs.end(); it++) {
                status = fmi1_getReal(fmi1_instance, &it->first, 1, it->second);
            }
            for(it = mIntOutputs.begin(); it != mIntOutputs.end(); it++) {
                int temp;
                status = fmi1_getInteger(fmi1_instance, &it->first, 1, &temp);
                (*it->second) = temp;
            }
            for(it = mBoolOutputs.begin(); it != mBoolOutputs.end(); it++) {
                fmi1Boolean temp;
                status = fmi1_getBoolean(fmi1_instance, &it->first, 1, &temp);
                (*it->second) = temp;
            }
        }
        else if(mFmiVersion == fmiVersion2) {
            if(NULL == fmu) {
                return;
            }

            fmi2Status status;

            //Forward inputs
            std::map<fmi2ValueReference,double*>::iterator it;
            for(it = mRealInputs.begin(); it != mRealInputs.end(); it++) {
                status = fmi2_setReal(fmi2_instance, &it->first, 1, it->second);
            }
            for(it = mIntInputs.begin(); it != mIntInputs.end(); it++) {
                int value = (int)lround(*it->second);
                status = fmi2_setInteger(fmi2_instance, &it->first, 1, &value);
            }
            for(it = mBoolInputs.begin(); it != mBoolInputs.end(); it++) {
                int value = int(*it->second);
                status = fmi2_setBoolean(fmi2_instance, &it->first, 1, &value);
            }

            if(fmi2_getSupportsCoSimulation(fmu)) {
                //Take step
                status = fmi2_doStep(fmi2_instance, mTime-mTimestep, mTimestep, fmi2True);
                if (status != fmi2OK) {
                    stopSimulation("fmi2DoStep() failed, status = "+to_hstring(status));
                    return;
                }
            }
            else {
                // FMI 2 for model exchange

                // Save the initial model state
                mStatesPrev = mStates;
                mEventIndicatorsPrev = mEventIndicators;

                // Start time for the integration
                double t = mTime-mTimestep;

                while(t < mTime) {
                    // Integrate using implicit Euler from start time to end time
                    solve(mTime, mTime-t);

                    fmi2_setContinuousStates(fmi2_instance, mStates.data(), mNumStates);

                    //Check if there were any state events during the step
                    bool stateEvent = false;
                    if (mNumEventIndicators > 0) {
                        fmi2_getEventIndicators(fmi2_instance, mEventIndicators.data(), mNumEventIndicators);
                        for(size_t i = 0; i < mNumEventIndicators; ++i) {
                            if((mEventIndicators[i] > 0.0) != (mEventIndicatorsPrev[i] > 0.0)) {
                                stateEvent = true;
                                break;
                            }
                        }
                    }

                    fmi2_setTime(fmi2_instance, mTime);


                     if(!stateEvent) {
                         break;  //No event, step finished!
                     }
                     else {
                        //An event was detected, narrow down time window to find event time

                        double left  = t;
                        double right = mTime;

                        std::vector<double> eventIndicatorsLeft = mEventIndicatorsPrev;
                        double eventTolerance = std::min(1e-6, 0.01*mTimestep);

                        while ((right - left) > eventTolerance) {
                            const double mid = 0.5 * (left + right);

                            // Reset states to beginning of time window
                            fmi2_setTime(fmi2_instance, t);
                            fmi2_setContinuousStates(fmi2_instance, mStatesPrev.data(), mNumStates);

                            // Integrate over first half of the time window
                            solve(t, mid-t);

                            fmi2_setTime(fmi2_instance, mid);
                            fmi2_setContinuousStates(fmi2_instance, mStates.data(), mNumStates);
                            fmi2_getEventIndicators(fmi2_instance, mEventIndicators.data(), mNumEventIndicators);

                            //Check if there were any eventse during first half of time window
                            bool stateEvent = false;
                            for(size_t i = 0; i < mNumEventIndicators; ++i) {
                                if((eventIndicatorsLeft[i] > 0.0) != (mEventIndicators[i] > 0.0)) {
                                    stateEvent = true;
                                    break;
                                }
                            }
                            if (stateEvent) {
                                //Event in first half, so narrow down to first half
                                right = mid;
                            }
                            else
                            {
                                //No event in first half, so narrow down window to second half
                                left = mid;
                                eventIndicatorsLeft = mEventIndicators;
                            }
                        }

                        //Detected event time is middle of final narrow window
                        const double te = 0.5 * (left + right);

                        //Reset to start time for current step
                        fmi2_setTime(fmi2_instance, t);
                        fmi2_setContinuousStates(fmi2_instance, mStatesPrev.data(), mNumStates);

                        //Integrate to event time
                        solve(te, te-t);

                        fmi2_setTime(fmi2_instance, te);
                        fmi2_setContinuousStates(fmi2_instance, mStates.data(), mNumStates);

                        //Perform event iteration
                        fmi2_enterEventMode(fmi2_instance);

                        bool newDiscreteStatesNeeded = true;

                        mEventInfo.newDiscreteStatesNeeded = fmi2True;
                        mEventInfo.terminateSimulation = fmi2False;
                        int iterations = 0;
                        while (mEventInfo.newDiscreteStatesNeeded) {
                            fmi2_newDiscreteStates(fmi2_instance, &mEventInfo);

                            //Limit maximum number of event iterations
                            ++iterations;
                            if(iterations > 100) {
                                stopSimulation("Event iteration reached maximmum number of iterations.");
                                break;
                            }
                        }

                        fmi2_enterContinuousTimeMode(fmi2_instance);

                        //Continue integrating from event time
                        t = te;

                        fmi2_getContinuousStates(fmi2_instance, mStatesPrev.data(), mNumStates);
                        fmi2_getEventIndicators(fmi2_instance, mEventIndicatorsPrev.data(), mNumEventIndicators);
                     }
                 }
            }

            //Forward outputs
            for(it = mRealOutputs.begin(); it != mRealOutputs.end(); it++) {
                status = fmi2_getReal(fmi2_instance, &it->first, 1, it->second);
            }
            for(it = mIntOutputs.begin(); it != mIntOutputs.end(); it++) {
                int temp;
                status = fmi2_getInteger(fmi2_instance, &it->first, 1, &temp);
                (*it->second) = temp;
            }
            for(it = mBoolOutputs.begin(); it != mBoolOutputs.end(); it++) {
                int temp;
                status = fmi2_getBoolean(fmi2_instance, &it->first, 1, &temp);
                (*it->second) = temp;
            }
        }
        else { //FMI 3
            if(NULL == fmu) {
                return;
            }
            fmi3Status status;

            //Forward inputs
            std::map<fmi3ValueReference,double*>::iterator itr;
            for(itr = mFloat64Inputs.begin(); itr != mFloat64Inputs.end(); itr++) {
                fmi3Float64 value = (fmi3Float64)(*itr->second);
                status = fmi3_setFloat64(fmi3_instance, &itr->first, 1, &value, 1);
            }
            for(itr = mFloat32Inputs.begin(); itr != mFloat32Inputs.end(); itr++) {
                fmi3Float32 value = (fmi3Float32)(*itr->second);
                status = fmi3_setFloat32(fmi3_instance, &itr->first, 1, &value, 1);
            }
            std::map<fmi3ValueReference,double*>::iterator itb;
            for(itb = mBoolInputs.begin(); itb != mBoolInputs.end(); ++itb) {
                bool value = ((*itb->second) > 0.5);
                status = fmi3_setBoolean(fmi3_instance, &itb->first, 1, &value, 1);
            }
            std::map<fmi3ValueReference,double*>::iterator iti;
            for(iti = mInt64Inputs.begin(); iti != mInt64Inputs.end(); ++iti) {
                fmi3Int64 value = (fmi3Int64)lround(*iti->second);
                status = fmi3_setInt64(fmi3_instance, &iti->first, 1, &value, 1);
            }
            for(iti = mInt32Inputs.begin(); iti != mInt32Inputs.end(); ++iti) {
                fmi3Int32 value = (fmi3Int32)lround(*iti->second);
                status = fmi3_setInt32(fmi3_instance, &iti->first, 1, &value, 1);
            }
            for(iti = mInt16Inputs.begin(); iti != mInt16Inputs.end(); ++iti) {
                fmi3Int16 value = (fmi3Int16)lround(*iti->second);
                status = fmi3_setInt16(fmi3_instance, &iti->first, 1, &value, 1);
            }
            for(iti = mInt8Inputs.begin(); iti != mInt8Inputs.end(); ++iti) {
                fmi3Int8 value = (fmi3Int8)lround(*iti->second);
                status = fmi3_setInt8(fmi3_instance, &iti->first, 1, &value, 1);
            }
            for(iti = mUInt64Inputs.begin(); iti != mUInt64Inputs.end(); ++iti) {
                fmi3UInt64 value = (fmi3UInt64)lround(*iti->second);
                status = fmi3_setUInt64(fmi3_instance, &iti->first, 1, &value, 1);
            }
            for(iti = mUInt32Inputs.begin(); iti != mUInt32Inputs.end(); ++iti) {
                fmi3UInt32 value = (fmi3UInt32)lround(*iti->second);
                status = fmi3_setUInt32(fmi3_instance, &iti->first, 1, &value, 1);
            }
            for(iti = mUInt16Inputs.begin(); iti != mUInt16Inputs.end(); ++iti) {
                fmi3UInt16 value = (fmi3UInt16)lround(*iti->second);
                status = fmi3_setUInt16(fmi3_instance, &iti->first, 1, &value, 1);
            }
            for(iti = mUInt8Inputs.begin(); iti != mUInt8Inputs.end(); ++iti) {
                fmi3UInt8 value = (fmi3UInt8)lround(*iti->second);
                status = fmi3_setUInt8(fmi3_instance, &iti->first, 1, &value, 1);
            }


            //Take step
            if(mFmi3SupportsCoSimulation) {
                bool eventEncountered, terminateSimulation, earlyReturn;
                double lastT;
                status = fmi3_doStep(fmi3_instance, mTime, mTimestep, fmi3True, &eventEncountered, &terminateSimulation, &earlyReturn, &lastT);
                if (status != fmi3OK) {
                    stopSimulation("fmi3DoStep() failed, status = "+to_hstring(status));
                    return;
                }
            }
            else {
                mStatesPrev = mStates;
                mEventIndicatorsPrev = mEventIndicators;
                double t = mTime-mTimestep;
                while(t < mTime) {
                    if(!solve(mTime, mTime-t)) {
                        stopSimulation("FMI 3 "+mIntegrationMethods[(size_t)mIntegrationMethod]+" solver failed.");
                        return;
                    }
                    status = fmi3_setContinuousStates(fmi3_instance, mStates.data(), mNumStates);
                    if(status != fmi3OK) {
                        stopSimulation("fmi3SetContinuousStates() failed, status = "+to_hstring(status));
                        return;
                    }
                    bool stateEvent = false;
                    if(mNumEventIndicators > 0) {
                        status = fmi3_getEventIndicators(fmi3_instance, mEventIndicators.data(), mNumEventIndicators);
                        if(status != fmi3OK) {
                            stopSimulation("fmi3GetEventIndicators() failed, status = "+to_hstring(status));
                            return;
                        }
                        for(size_t i = 0; i < mNumEventIndicators; ++i) {
                            if((mEventIndicators[i] > 0.0) != (mEventIndicatorsPrev[i] > 0.0)) {
                                stateEvent = true;
                                break;
                            }
                        }
                    }
                    status = fmi3_setTime(fmi3_instance, mTime);
                    if(status != fmi3OK) {
                        stopSimulation("fmi3SetTime() failed, status = "+to_hstring(status));
                        return;
                    }
                    if(!stateEvent) {
                        break;
                    }

                    double left = t;
                    double right = mTime;
                    std::vector<double> eventIndicatorsLeft = mEventIndicatorsPrev;
                    const double eventTolerance = std::min(1e-6, 0.01*mTimestep);
                    while((right-left) > eventTolerance) {
                        const double mid = 0.5*(left+right);
                        fmi3_setTime(fmi3_instance, t);
                        fmi3_setContinuousStates(fmi3_instance, mStatesPrev.data(), mNumStates);
                        if(!solve(t, mid-t)) {
                            stopSimulation("FMI 3 implicit Euler event iteration failed.");
                            return;
                        }
                        fmi3_setTime(fmi3_instance, mid);
                        fmi3_setContinuousStates(fmi3_instance, mStates.data(), mNumStates);
                        fmi3_getEventIndicators(fmi3_instance, mEventIndicators.data(), mNumEventIndicators);
                        bool eventInFirstHalf = false;
                        for(size_t i = 0; i < mNumEventIndicators; ++i) {
                            if((eventIndicatorsLeft[i] > 0.0) != (mEventIndicators[i] > 0.0)) {
                                eventInFirstHalf = true;
                                break;
                            }
                        }
                        if(eventInFirstHalf) {
                            right = mid;
                        }
                        else {
                            left = mid;
                            eventIndicatorsLeft = mEventIndicators;
                        }
                    }

                    const double eventTime = 0.5*(left+right);
                    fmi3_setTime(fmi3_instance, t);
                    fmi3_setContinuousStates(fmi3_instance, mStatesPrev.data(), mNumStates);
                    if(!solve(eventTime, eventTime-t)) {
                        stopSimulation("FMI 3 implicit Euler event integration failed.");
                        return;
                    }
                    fmi3_setTime(fmi3_instance, eventTime);
                    fmi3_setContinuousStates(fmi3_instance, mStates.data(), mNumStates);
                    status = fmi3_enterEventMode(fmi3_instance);
                    if(status != fmi3OK) {
                        stopSimulation("fmi3EnterEventMode() failed, status = "+to_hstring(status));
                        return;
                    }
                    fmi3Boolean discreteStatesNeedUpdate = fmi3True;
                    fmi3Boolean terminateSimulation = fmi3False;
                    fmi3Boolean nominalsChanged = fmi3False;
                    fmi3Boolean statesChanged = fmi3False;
                    fmi3Boolean nextEventTimeDefined = fmi3False;
                    fmi3Float64 nextEventTime = 0.0;
                    size_t iterations = 0;
                    while(discreteStatesNeedUpdate) {
                        status = fmi3_updateDiscreteStates(fmi3_instance, &discreteStatesNeedUpdate, &terminateSimulation,
                                                           &nominalsChanged, &statesChanged, &nextEventTimeDefined, &nextEventTime);
                        if(status != fmi3OK || terminateSimulation) {
                            stopSimulation("fmi3UpdateDiscreteStates() failed, status = "+to_hstring(status));
                            return;
                        }
                        if(++iterations > 100) {
                            stopSimulation("FMI 3 event iteration reached maximum number of iterations.");
                            return;
                        }
                    }
                    status = fmi3_enterContinuousTimeMode(fmi3_instance);
                    if(status != fmi3OK) {
                        stopSimulation("fmi3EnterContinuousTimeMode() failed, status = "+to_hstring(status));
                        return;
                    }
                    t = eventTime;
                    fmi3_getContinuousStates(fmi3_instance, mStatesPrev.data(), mNumStates);
                    if(mNumEventIndicators > 0) {
                        fmi3_getEventIndicators(fmi3_instance, mEventIndicatorsPrev.data(), mNumEventIndicators);
                    }
                }
            }

            //Forward outputs
            std::map<fmi3ValueReference,double*>::iterator it;
            for(it = mFloat64Outputs.begin(); it != mFloat64Outputs.end(); it++) {
                fmi3Float64 value;
                status = fmi3_getFloat64(fmi3_instance, &it->first, 1, &value, 1);
                (*it->second) = (double)value;
            }
            for(it = mFloat32Outputs.begin(); it != mFloat32Outputs.end(); it++) {
                fmi3Float32 value;
                status = fmi3_getFloat32(fmi3_instance, &it->first, 1, &value, 1);
                (*it->second) = (double)value;
            }
            for(it = mInt64Outputs.begin(); it != mInt64Outputs.end(); it++) {
                fmi3Int64 value;
                status = fmi3_getInt64(fmi3_instance, &it->first, 1, &value, 1);
                (*it->second) = (double)value;
            }
            for(it = mInt32Outputs.begin(); it != mInt32Outputs.end(); it++) {
                fmi3Int32 value;
                status = fmi3_getInt32(fmi3_instance, &it->first, 1, &value, 1);
                (*it->second) = (double)value;
            }
            for(it = mInt16Outputs.begin(); it != mInt16Outputs.end(); it++) {
                fmi3Int16 value;
                status = fmi3_getInt16(fmi3_instance, &it->first, 1, &value, 1);
                (*it->second) = (double)value;
            }
            for(it = mInt8Outputs.begin(); it != mInt8Outputs.end(); it++) {
                fmi3Int8 value;
                status = fmi3_getInt8(fmi3_instance, &it->first, 1, &value, 1);
                (*it->second) = (double)value;
            }
            for(it = mUInt64Outputs.begin(); it != mUInt64Outputs.end(); it++) {
                fmi3UInt64 value;
                status = fmi3_getUInt64(fmi3_instance, &it->first, 1, &value, 1);
                (*it->second) = (double)value;
            }
            for(it = mUInt32Outputs.begin(); it != mUInt32Outputs.end(); it++) {
                fmi3UInt32 value;
                status = fmi3_getUInt32(fmi3_instance, &it->first, 1, &value, 1);
                (*it->second) = (double)value;
            }
            for(it = mUInt16Outputs.begin(); it != mUInt16Outputs.end(); it++) {
                fmi3UInt16 value;
                status = fmi3_getUInt16(fmi3_instance, &it->first, 1, &value, 1);
                (*it->second) = (double)value;
            }
            for(it = mUInt8Outputs.begin(); it != mUInt8Outputs.end(); it++) {
                fmi3UInt8 value;
                status = fmi3_getUInt8(fmi3_instance, &it->first, 1, &value, 1);
                (*it->second) = (double)value;
            }
            for(it = mBoolOutputs.begin(); it != mBoolOutputs.end(); it++) {
                bool temp;
                status = fmi3_getBoolean(fmi3_instance, &it->first, 1, &temp, 1);
                (*it->second) = temp;
            }
        }
    }

    void finalize()
    {
        if(mFmiVersion == fmiVersion1) {
            if(fmi1_instance == NULL) {
                return;
            }
            if(mReinstantiate)
            {
                addDebugMessage("Calling: fmi1Terminate");
                if(mFmi1ModelExchange) fmi1_terminate(fmi1_instance);
                else fmi1_terminateSlave(fmi1_instance);
                addDebugMessage("Calling: fmi1FreeSlaveInstance");
                mIsInstantiated = false;
                if(mFmi1ModelExchange) fmi1_freeModelInstance(fmi1_instance);
                else fmi1_freeSlaveInstance(fmi1_instance);
            }
            else {
                addDebugMessage("Calling: fmi1Reset");
                if(!mFmi1ModelExchange) fmi1_resetSlave(fmi1_instance);
            }
        }
        else if(mFmiVersion == fmiVersion2) {
            if(fmi2_instance == NULL) {
                return;
            }
            if(mReinstantiate) {
                addDebugMessage("Calling: fmi2FreeInstance");
                mIsInstantiated = false;
                fmi2_freeInstance(fmi2_instance);
            }
            else {
                addDebugMessage("Calling: fmi2Reset");
                fmi2_reset(fmi2_instance);
            }
        }
        else {
            if(fmi3_instance == NULL) {
                return;
            }
            if(mReinstantiate) {
                addDebugMessage("Calling: fmi3Terminate");
                fmi3_terminate(fmi3_instance);
                addDebugMessage("Calling: fmi3FreeInstance");
                mIsInstantiated = false;
                fmi3_freeInstance(fmi3_instance);
            }
            else {
                addDebugMessage("Calling: fmi3Reset");
                fmi3_reset(fmi3_instance);
            }
        }
    }

    void deconfigure()
    {
        if(mFmiVersion == fmiVersion1) {
            if(NULL == fmu) {
                return;
            }
            addDebugMessage("Calling: fmi3FreeSlaveInstance");
            if(mIsInstantiated) {
                mIsInstantiated = false;
                if(mFmi1ModelExchange) {
                    fmi1_freeModelInstance(fmi1_instance);
                }
                else {
                    fmi1_freeSlaveInstance(fmi1_instance);
                }
            }
            fmi4c_freeFmu(fmu);
            fmi1_instance = NULL;
            fmu = NULL;
        }
        else if(mFmiVersion == fmiVersion2) {
            if(NULL == fmu) {
                return;
            }
            addDebugMessage("Calling: fmi2FreeInstance");
            if(mIsInstantiated) {
                mIsInstantiated = false;
                fmi2_freeInstance(fmi2_instance);
            }
            fmi4c_freeFmu(fmu);
            fmi2_instance = NULL;
            fmu = NULL;
        }
        else {
            if(NULL == fmu) {
                return;
            }
            addDebugMessage("Calling: fmi3FreeInstance");
            if(mIsInstantiated) {
                mIsInstantiated = false;
                fmi3_freeInstance(fmi3_instance);
            }
            fmi4c_freeFmu(fmu);
            fmi3_instance = NULL;
            fmu = NULL;
        }
    }


    //! @brief Replaces all illegal characters in the string with underscores, so that it can be used as a variable name.
    //! @param [in] rName Input string
    //! @returns Input string with illegal characters replaced with underscore
    //! @todo Check if variable/parameter exist in model already and append number if so
    HString toValidHopsanVarName(const HString &rName)
    {
        HString ret = rName;
        for (size_t i=0; i<ret.size(); ++i) {
            if (!(((ret[i] >= LOWERCASE_LOW) && (ret[i] <= LOWERCASE_HIGH)) ||
                  ((ret[i] >= UPPERCASE_LOW) && (ret[i] <= UPPERCASE_HIGH)) ||
                  ((ret[i] >= NUMBERS_LOW)   && (ret[i] <= NUMBERS_HIGH))   ||
                  (ret[i] == UNDERSCORE)))
            {
                ret[i] = '_';
            }
        }


        if(ret != rName) {
            mOriginalPortNamesMap.insert(std::pair<HString, HString>(ret, rName));
        }

        return ret;
    }

    //! @brief Help function for evaluating FMU derivatives
    //! @param [in] t Simulation time
    //! @param [in] x State vector
    //! @param [out] xdot State derivatives
    bool evaluateDerivatives(double t, const std::vector<double>& x, std::vector<double>& xdot)
    {
        if(mFmiVersion == fmiVersion1) {
            fmi1_setTime(fmi1_instance, t);
            fmi1_setContinuousStates(fmi1_instance, x.data(), mNumStates);
            return fmi1_getDerivatives(fmi1_instance, xdot.data(), mNumStates) == fmi1OK;
        }
        if(mFmiVersion == fmiVersion2) {
            fmi2_setTime(fmi2_instance, t);
            fmi2_setContinuousStates(fmi2_instance, x.data(), mNumStates);
            return fmi2_getDerivatives(fmi2_instance, xdot.data(), mNumStates) == fmi2OK;
        }

        //Assume version 3
        fmi3_setTime(fmi3_instance, t);
        fmi3_setContinuousStates(fmi3_instance, x.data(), mNumStates);
        return fmi3_getContinuousStateDerivatives(fmi3_instance, xdot.data(), mNumStates) == fmi3OK;
    }

    //! @brief Compute dense jacobian
    //! @param [in] x State vector
    //! @param [in] f0 Derivatives
    //! @param [out] J Jacobian matrix
    bool computeJacobian(double t,
                         const std::vector<double>& x,
                         const std::vector<double>& f0,
                         std::vector<std::vector<double>>& J)
    {
        J.assign(mNumStates, std::vector<double>(mNumStates, 0.0));

        std::vector<double> xPerturbed = x;
        std::vector<double> fPerturbed(mNumStates);

        for (size_t j = 0; j < mNumStates; ++j) {
            const double h = std::max(1e-8, 1e-6 * std::fabs(x[j]));
            xPerturbed[j] = x[j] + h;

            evaluateDerivatives(t, xPerturbed, fPerturbed);

            for (size_t i = 0; i < mNumStates; ++i) {
                J[i][j] = (fPerturbed[i] - f0[i]) / h;
            }
            xPerturbed[j] = x[j];
        }
        return true;
    }

    //! @brief Integrates using specified integration method from endTime-stepSize to endTime
    //! @param [in] endTime End time of the integration
    //! @param [in] stepSize Step size for the integration
    bool solve(double endTime, double stepSize)
    {
        if(mIntegrationMethod == (int)IntegrationMethods::ExplicitEuler) {
            return solveExplicitEuler(endTime, stepSize);
        }
        else if(mIntegrationMethod == (int)IntegrationMethods::ImplicitEuler) {
            return newtonSolveImplicitEuler(endTime, stepSize);
        }
        else if(mIntegrationMethod == (int)IntegrationMethods::CVODE) {
            return solveCVODE(endTime, stepSize);
        }
        else {
            return false;   //Should never happen
        }
    }

    static int cvodeRhs(realtype t, N_Vector y, N_Vector ydot, void *userData)
    {
        FMIWrapperQ *wrapper = static_cast<FMIWrapperQ*>(userData);
        std::vector<double> states(wrapper->mNumStates);
        std::vector<double> derivatives(wrapper->mNumStates);
        for(size_t i=0; i<wrapper->mNumStates; ++i) {
                states[i] = NV_Ith_S(y, (sunindextype)i);
            }
        if(!wrapper->evaluateDerivatives(t, states, derivatives)) {
                return -1;
            }
        for(size_t i=0; i<wrapper->mNumStates; ++i) {
                NV_Ith_S(ydot, (sunindextype)i) = derivatives[i];
            }
        return 0;
    }

    //! @brief Integrates using CVODE from endTime-stepSize to endTime
    bool solveCVODE(double endTime, double stepSize)
    {
    if(mNumStates == 0) {
            return true;
        }

        const double startTime = endTime - stepSize;
    void *cvodeMem = CVodeCreate(CV_BDF);
    N_Vector states = N_VNew_Serial((sunindextype)mNumStates);
    SUNMatrix matrix = states ? SUNDenseMatrix((sunindextype)mNumStates, (sunindextype)mNumStates) : NULL;
    SUNLinearSolver linearSolver = (states && matrix) ? SUNLinSol_Dense(states, matrix) : NULL;
    int status = CV_SUCCESS;
    HString failedOperation;

        if(!cvodeMem) {
            failedOperation = "CVodeCreate";
        }
    else if(!states) {
            failedOperation = "N_VNew_Serial";
        }
    else if(!matrix) {
            failedOperation = "SUNDenseMatrix";
        }
    else if(!linearSolver) {
            failedOperation = "SUNLinSol_Dense";
        }
    else {
        for(size_t i=0; i<mNumStates; ++i) {
            NV_Ith_S(states, (sunindextype)i) = mStatesPrev[i];
        }
        status = CVodeSetUserData(cvodeMem, this);
        if(status != CV_SUCCESS) {
            failedOperation = "CVodeSetUserData";
        }
        else if((status = CVodeInit(cvodeMem, cvodeRhs, startTime, states)) != CV_SUCCESS) {
            failedOperation = "CVodeInit";
        }
        else if((status = CVodeSetLinearSolver(cvodeMem, linearSolver, matrix)) != CV_SUCCESS) {
            failedOperation = "CVodeSetLinearSolver";
        }
        else if((status = CVodeSStolerances(cvodeMem, mTolerance, mTolerance)) != CV_SUCCESS) {
            failedOperation = "CVodeSStolerances";
        }
        else {
            realtype reachedTime = startTime;
            status = CVode(cvodeMem, endTime, states, &reachedTime, CV_NORMAL);
            if(status < 0) {
                    failedOperation = "CVode";
                }
            else {
                    for(size_t i=0; i<mNumStates; ++i) {
                            mStates[i] = NV_Ith_S(states, (sunindextype)i);
                        }
                }
            }
        }

        if(cvodeMem) {
            CVodeFree(&cvodeMem);
        }
        if(linearSolver) {
            SUNLinSolFree(linearSolver);
        }
        if(matrix) {
            SUNMatDestroy(matrix);
        }
        if(states) {
            N_VDestroy(states);
        }

        if(!failedOperation.empty()) {
            HString message = "CVODE integration failed in "+failedOperation;
            if(status != CV_SUCCESS) {
                message += " (status "+to_hstring(status)+")";
            }
            stopSimulation(message+".");
            return false;
        }
        return true;
    }


    //! @brief Integrates using explicit Euler from endTime-stepSize to endTime
    //! @param [in] endTime End time of the integration
    //! @param [in] stepSize Step size for the integration
    bool solveExplicitEuler(double endTime, double stepSize)
    {
        std::vector<double> f(mNumStates);
        evaluateDerivatives(endTime-stepSize, mStatesPrev, f);
        for (size_t i = 0; i < mNumStates; ++i) {
            mStates[i] = mStatesPrev[i] + stepSize*f[i];
        }
        return true;
    }

    //! @brief Integrates using implicit Euler from endTime-stepSize to endTime
    //! @param [in] endTime End time of the integration
    //! @param [in] stepSize Step size for the integration
    bool newtonSolveImplicitEuler(double endTime, double stepSize)
    {
        std::vector<double> xNew = mStatesPrev;  // explicit-Euler-ish initial guess
        std::vector<double> f(mNumStates), R(mNumStates), delta(mNumStates);
        std::vector<std::vector<double>> J, A;

        for (size_t it = 0; it < mMaxNewtonIt; ++it) {
            evaluateDerivatives(endTime, xNew, f);

            for (size_t i = 0; i < mNumStates; ++i) {
                R[i] = xNew[i] - mStatesPrev[i] - stepSize * f[i];
            }

            double resNorm = 0.0;
            for (double r : R) resNorm += r * r;
            resNorm = std::sqrt(resNorm);

            if (resNorm < mNewtonTol) {

                mStates = xNew;
                return true;
            }

            computeJacobian(endTime, xNew, f, J);

            // A = I - dt * J
            A = J;
            for (size_t i = 0; i < mNumStates; ++i) {
                for (size_t k = 0; k < mNumStates; ++k) {
                    A[i][k] *= -stepSize;
                }
                A[i][i] += 1.0;
            }

            std::vector<double> rhs(mNumStates);
            for (size_t i = 0; i < mNumStates; ++i) rhs[i] = -R[i];

            if (!luSolve(A, rhs, delta)) {
                stopSimulation("Jacobian is singular!");
                return false;  // singular Jacobian
            }

            for (size_t i = 0; i < mNumStates; ++i) {
                xNew[i] += delta[i];
            }
        }

        stopSimulation("Newwton iteration failed to converge!");
        return false;  // did not converge within mMaxNewtonIt iterations
    }

    //! @brief Solve the system A*x=b using LU decomposition
    bool luSolve(std::vector<std::vector<double>> A, std::vector<double> b,
                 std::vector<double>& x)
    {
        const size_t n = A.size();
        x.assign(n, 0.0);

        for (size_t k = 0; k < n; ++k) {
            size_t piv = k;
            double maxVal = std::fabs(A[k][k]);
            for (size_t i = k + 1; i < n; ++i) {
                if (std::fabs(A[i][k]) > maxVal) {
                    maxVal = std::fabs(A[i][k]);
                    piv = i;
                }
            }
            if (maxVal < 1e-14) {
                return false;  // singular (to working precision)
            }
            if (piv != k) {
                std::swap(A[k], A[piv]);
                std::swap(b[k], b[piv]);
            }

            for (size_t i = k + 1; i < n; ++i) {
                const double factor = A[i][k] / A[k][k];
                for (size_t j = k; j < n; ++j) {
                    A[i][j] -= factor * A[k][j];
                }
                b[i] -= factor * b[k];
            }
        }

        for (int i = n - 1; i >= 0; --i) {
            double sum = b[i];
            for (int j = i + 1; j < n; ++j) {
                sum -= A[i][j] * x[j];
            }
            x[i] = sum / A[i][i];
        }
        return true;
    }
};

#endif
}

#endif // FMIWRAPPERQ_HPP
