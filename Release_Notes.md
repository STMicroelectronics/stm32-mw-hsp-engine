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
  - Firmware: Set of HSP Firmwares & Plugins

Here is the list of references to user documents:

  - [CHM:](Doc/chm/mw_hsp_engine.chm) HSP Engine Middleware Developer  Manual



# Update History

<label for="collapse-section2" aria-hidden="true">__v1.1.0 / 26-May-2026__</label>
<div>
## Main Changes

  - Add new HSP RAM firmware v1.7 for STM32U396x and STM32U3A6x
     - new **Direct_lib APIs** (*not supported for STM32U3C5, STM32U3B5*)
      <span style="color: #0050b3;">
        - HSP_ACC_VectF2U8, HSP_ACC_VectF2I8, HSP_ACC_VectF2U8Q, HSP_ACC_VectF2I8Q, HSP_ACC_VectF2I16
        - HSP_ACC_VectU82F, HSP_ACC_VectI82F, HSP_ACC_VectF2U16, HSP_ACC_VectU162F, HSP_ACC_VectI162F
      </span>

      - new **Proclist_lib APIs** (*not supported for STM32U3C5, STM32U3B5*)
        - **Scalar**: <span style="color: #0a7f3f;">HSP_SEQ_ScaF2U8Q, HSP_SEQ_ScaF2I8Q</span>
        - **Vector**: <span style="color: #0a7f3f;">HSP_SEQ_VectF2U8, HSP_SEQ_VectF2I8, HSP_SEQ_VectF2U8Q, HSP_SEQ_VectF2I8Q, HSP_SEQ_VectU82F,
                HSP_SEQ_VectI82F, HSP_SEQ_VectF2U16, HSP_SEQ_VectF2I16, HSP_SEQ_VectU162F, HSP_SEQ_VectI162F</span>
  - Add Software Security Level file (*<span style="color: #0050b3;">SW_Security_Level.md</span>*)
  - Add HSP_BRAM_AllocateHook weak function called by HSP_CORE_Init as an alternative solution for BRAM memory allocation
  - Add HSP_SEQ_RecordPLHook weak function called by HSP_CORE_Init as an alternative solution for Processing List recording
  - Enhance robustness of CNN functions
  - Enhance Code quality
  - Fix HSP BRAM unaligned read issue in st_hsp_memcpy utility
  - Fix STREAM Buffer TX management


## Contents
**Firmware ROM v1.1.7**
  Support by STM32U3C5, STM32U3B5 devices.

   FW RAM version     Comments
  ----------------   ----------
    v1.7              First official release

**Firmware ROM v1.1.10**
  Support by STM32U396x, STM32U3A6 devices.

   FW RAM version     Comments
  ----------------   ----------
    v1.7              First official release


## Known Limitations
  - wrong parameter type and naming for:
    - **HSP_ACC_VectMulSin_f32**: 3rd parameter is named **"startBuff"** but should be *"p_start_index"* and is expected to be in **"int32_t \*"** format instead of **"float32_t \*"**
    - **HSP_ACC_VectMulCos_f32**: 3rd parameter is named **"startBuff"** but should be *"p_start_index"* and is expected to be in **"int32_t \*"** format instead of **"float32_t \*"**
  - Processing function API discrepancy between U3-2M and U3 1.5M
  - HSP Plugins not supported


## Supported Devices
  - Support of STM32U3C5x/STM32U3B5xx devices.
  - Support of STM32U396x/STM32U3A6xx devices.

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