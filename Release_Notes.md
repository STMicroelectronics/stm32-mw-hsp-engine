---


# Release Notes for
# <mark>HSP Engine Middleware</mark>
Copyright &copy; 2026 STMicroelectronics\

[![ST logo](_htmresc/st_logo_2020.png)](https://www.st.com)

# Purpose

The HSP Engine Middleware allows to configure and process complex signal processing.

It provides some modules:

  - DSP Library: Set of DSP functions,
  - CNN Library: Set of CNN functions,
  - Direct Library: Set of functions to execute Direct Command provided by the HSP Firmware,
  - ProcList Library: Set of functions used to record a processing list,
  - Firmware: Set of HSP Firmwares

Here is the list of references to user documents:

  - [CHM:](Doc/chm/mw_hsp_engine.chm) HSP Engine Middleware Developer  Manual



# Update History

<label for="collapse-section6" aria-hidden="true">__v1.3.1 / 25-September-2026__</label>
<div>
## Main Changes

  - Fix check parameter issue in **HSP_CORE_Init()**
  - Remove unexpected #include "hsp_conf.h" from hsp_api_def.h
  - Updates template files


## Contents
**Firmware ROM v1.1.7**
  Support by STM32U3C5, STM32U3B5, STM32U396x, STM32U3A6 devices.

   FW RAM version     Comments
  ----------------   ----------
    v1.7              First official release
    v1.8              Support Vector Conversion and Periodic Windowing functions


## Known Limitations
  - HSP Plugins not supported
  - HSP Monitoring and Debug not supported
  - USE_HSP_ACC_DIRECT_COMMAND_SYNCHRONOUS must always be set to 1 to avoid incorrect calculation results when two Direct Command functions are called consecutively.
    The second Direct Command function may produce incorrect results.


## Supported Devices
  - Support of STM32U3C5x/STM32U3B5xx devices.
  - Support of STM32U396x/STM32U3A6xx devices.

</div>

<label for="collapse-section5" aria-hidden="true">__v1.3.0 / 11-September-2026__</label>
<div>
## Main Changes

  - Add Vectoriel Fast processing functions for Accelerator mode

      <span style="color: #0050b3;">
        - HSP_ACC_VectFastLn_f32, HSP_ACC_VectFastLog10_f32, HSP_ACC_VectFastLog2_f32, HSP_ACC_VectFastLogdB_f32.
      </span>

      <span style="color: #0050b3;">
        - HSP_ACC_VectFastExpe_f32, HSP_ACC_VectFastExp10_f32, HSP_ACC_VectFastExp2_f32, HSP_ACC_VectFastExpdB_f32.
      </span>


## Contents
**Firmware ROM v1.1.7**
  Support by STM32U3C5, STM32U3B5, **STM32U396x**, **STM32U3A6** devices.

   FW RAM version     Comments
  ----------------   ----------
    v1.7              First official release
    v1.8              Support Vector Conversion, Periodic Windowing and Vectoriel Fast processing functions


## Known Limitations
  - HSP Plugins not supported
  - HSP Monitoring and Debug not supported
  - USE_HSP_ACC_DIRECT_COMMAND_SYNCHRONOUS must always be set to 1 to avoid incorrect calculation results when two Direct Command functions are called consecutively.
    The second Direct Command function may produce incorrect results.


## Supported Devices
  - Support of STM32U3C5x/STM32U3B5xx devices.
  - Support of STM32U396x/STM32U3A6xx devices.

</div>

<label for="collapse-section4" aria-hidden="true">__v1.2.0 / 04-September-2026__</label>
<div>
## Main Changes

  - Add Firmware RAM **v1.8**

    - Support the Vector Conversion functions provided in the middleware HSP Engine v1.0.2
    - Support periodic windowing process

  - Add Periodic Windowing APIs

      <span style="color: #0050b3;">
        - HSP_ACC_WinPer_f32
        - HSP_SEQ_WinPer_f32
      </span>

  - **HSP_CORE_Init() Breaking change**

      The 2nd parameter is now a pointer to a structure of type **hsp_engine_hw_context_t** instead of a **void * **

      For legacy implementation, add the preprocessor directives in your project:

        - USE_HSP_ENGINE_LEGACY=1
        - USE_HSP_ENGINE_LEGACY_INIT=1

  - Rename of USE_HSP_ENGINE_PROCLIST_NOTIFICATION by **USE_HSP_ENGINE_PROCLIST_NOTIFICATION_IT**
  - Rename of HSP_TRGO_x by **HSP_SEQ_TRGO_x**
  - Enhance Code quality
  - Fix wrong 3rd parameter type and naming of **HSP_ACC_VectMulSin_f32** and **HSP_ACC_VectMulCos_f32**


## Contents
**Firmware ROM v1.1.7**
  Support by STM32U3C5, STM32U3B5, **STM32U396x**, **STM32U3A6** devices.

   FW RAM version     Comments
  ----------------   ----------
    v1.7              First official release
    v1.8              Support Vector Conversion and Periodic Windowing functions


## Known Limitations
  - HSP Plugins not supported
  - HSP Monitoring and Debug not supported
  - USE_HSP_ACC_DIRECT_COMMAND_SYNCHRONOUS must always be set to 1 to avoid incorrect calculation results when two Direct Command functions are called consecutively.
    The second Direct Command function may produce incorrect results.


## Supported Devices
  - Support of STM32U3C5x/STM32U3B5xx devices.
  - Support of STM32U396x/STM32U3A6xx devices.

</div>

<label for="collapse-section3" aria-hidden="true">__v1.0.2 / 26-June-2026__</label>
<div>
## Main Changes

  - Add new **Direct_lib APIs**
      <span style="color: #0050b3;">
        - HSP_ACC_VectF2U8, HSP_ACC_VectF2I8, HSP_ACC_VectF2U8Q, HSP_ACC_VectF2I8Q, HSP_ACC_VectF2I16
        - HSP_ACC_VectU82F, HSP_ACC_VectI82F, HSP_ACC_VectF2U16, HSP_ACC_VectU162F, HSP_ACC_VectI162F
      </span>
  - Add new **Proclist_lib APIs**
        - **Scalar**: <span style="color: #0a7f3f;">HSP_SEQ_ScaF2U8Q, HSP_SEQ_ScaF2I8Q</span>
        - **Vector**: <span style="color: #0a7f3f;">HSP_SEQ_VectF2U8, HSP_SEQ_VectF2I8, HSP_SEQ_VectF2U8Q, HSP_SEQ_VectF2I8Q, HSP_SEQ_VectU82F,
                      HSP_SEQ_VectI82F, HSP_SEQ_VectF2U16, HSP_SEQ_VectF2I16, HSP_SEQ_VectU162F, HSP_SEQ_VectI162F</span>

  - Add HSP_BRAM_AllocateHook weak function called by HSP_CORE_Init as an alternative solution for BRAM memory allocation
  - Add HSP_SEQ_RecordPLHook weak function called by HSP_CORE_Init as an alternative solution for Processing List recording
  - Enhance robustness of CNN functions
  - Enhance Code quality
  - Fix HSP BRAM unaligned read issue in st_hsp_memcpy utility
  - Fix STREAM Buffer TX management


## Contents
**Firmware ROM v1.1.7**
  Support by STM32U3C5, STM32U3B5, **STM32U396x**, **STM32U3A6** devices.

   FW RAM version     Comments
  ----------------   ----------
    v1.7              First official release


## Known Limitations
  - wrong parameter type and naming for:
    - **HSP_ACC_VectMulSin_f32**: 3rd parameter is named **"startBuff"** but should be *"p_start_index"* and is expected to be in **"int32_t \*"** format instead of **"float32_t \*"**
    - **HSP_ACC_VectMulCos_f32**: 3rd parameter is named **"startBuff"** but should be *"p_start_index"* and is expected to be in **"int32_t \*"** format instead of **"float32_t \*"**
  - HSP Plugins not supported
  - **The new Direct_lib and Proclist_lib APIs are not supported by the HSP FW RAM v1.7 (CROM v1.1.7), and are therefore not functional in this release.**


## Supported Devices
  - Support of STM32U3C5x/STM32U3B5xx devices.
  - **Support of STM32U396x/STM32U3A6xx devices.**

</div>

<label for="collapse-section2" aria-hidden="true">__v1.0.1 / 8-June-2026__</label>
<div>
## Main Changes
  - Add Software Security Level file (*<span style="color: #0050b3;">SW_Security_Level.md</span>*)


## Contents
**Firmware ROM v1.1.7**
  Support by STM32U3C5, STM32U3B5 devices.

   FW RAM version     Comments
  ----------------   ----------
    v1.7              First official release


## Known Limitations
  - HSP Plugins not supported


## Supported Devices
  - Support of STM32U3C5x/STM32U3B5xx devices.


</div>

<label for="collapse-section1" aria-hidden="true">__v1.0.0 / 21-January-2026__</label>
<div>
## Main Changes
  - First official release

## Contents
**Firmware ROM v1.1.7**

   FW RAM version     Comments
  ----------------   ----------
    v1.7              First official release


## Known Limitations
  - None


## Supported Devices
  - Support of STM32U3C5x/STM32U3B5xx devices.


</div>


For complete documentation on STM32,
visit: [www.st.com/stm32](https://www.st.com/stm32)

*This release note uses up to date web standards and, for this reason, should not be opened with Internet Explorer but preferably with popular browsers such as Google Chrome, Mozilla Firefox, Opera or Microsoft Edge.*
<abbr title="Based on template cx566953 version 2.0">Info</abbr>