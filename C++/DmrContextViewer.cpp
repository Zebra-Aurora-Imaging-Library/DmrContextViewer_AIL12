///////////////////////////////////////////////////////////////////////////////
// Aurora Imaging Library
// Filename:    DMRContextViewer.cpp
//
// Description: This example inquires the settings and the fonts of an
//              interactively restored Dot Matrix Reader (SureDotOCR®) context.
//              The inquired values are either displayed on screen
//              or saved to disk depending on user's choice.
//
// © 1992-2026 Zebra Technologies Corp. and/or its affiliates
// All Rights Reserved
///////////////////////////////////////////////////////////////////////////////

#include <AIL.h>
#include <sstream>

// Output context info. to text file (if chosen)
AIL_CONST_TEXT_PTR OUTPUT_FILE  = M_TEMP_DIR AIL_TEXT("MdmrContext.txt");

// Define the struct of the settings.
class CDMRInquirer
   {
   AIL_INT    _DefaultSystem;
   AIL_DOUBLE _DotDiameter;
   AIL_INT    _ForegroundValue;
   AIL_DOUBLE _ItalicAngle;
   AIL_INT    _ItalicAngleMode;
   AIL_DOUBLE _MaxIntensity;
   AIL_INT    _MaxIntensityMode;
   AIL_INT    _MinContrast;
   AIL_INT    _MinContrastMode;
   AIL_DOUBLE _MinIntensity;
   AIL_INT    _MinIntensityMode;
   AIL_INT    _NbOfFont;
   AIL_INT    _NbOfStringModels;
   AIL_DOUBLE _SpaceSizeMax;
   AIL_INT    _SpaceSizeMaxMode;
   AIL_DOUBLE _SpaceSizeMin;
   AIL_INT    _SpaceSizeMinMode;
   AIL_DOUBLE _StringAngle;
   AIL_INT    _StringAngleMode;
   AIL_INT    _StringAngleInputUnits;
   AIL_DOUBLE _TextBlockHeight;
   AIL_INT    _TextBlockSizeMode;
   AIL_DOUBLE _TextBlockWidth;
   AIL_DOUBLE _TimeOut;

   // String model parameters.
   AIL_DOUBLE _CharAcceptance;
   AIL_INT    _NbOfConstrainedPositions;
   AIL_DOUBLE _StringAcceptance;
   AIL_DOUBLE _StringCertainty;
   AIL_DOUBLE _StringIndexValue;
   AIL_DOUBLE _StringLabelValue;
   AIL_INT    _StringRank;
   AIL_INT    _StringSizeMax;
   AIL_INT    _StringSizeMin;

   // Font parameters.
   AIL_INT    _ConstraintPosition;
   AIL_INT    _ConstraintType;
   AIL_INT    _FontLabel;
   AIL_INT    _FontSizeColumns;
   AIL_INT    _FontSizeRows;
   AIL_INT    _FontSizeTemplate;
   AIL_INT    _NbOfChars;
   AIL_INT    _NbOfPermittedChars;

   // Inquiry functions
   void InquireSettings    (AIL_ID DmrCntxId, AIL_FILE OutputTarget);
   void InquireStringModel (AIL_ID DmrCntxId, AIL_FILE OutputTarget);
   void InquireAndPrintFont(AIL_ID DmrCntxId, AIL_FILE OutputTarget);

   // Helper functions
   static AIL_CONST_TEXT_PTR DefToStr(AIL_INT TheDef);
   static void PrintConstraintInfo(AIL_ID DmrCntxId, AIL_INT ConstraintType, AIL_CONST_TEXT_PTR CharListPtr, AIL_INT ConstraintFontLabel, AIL_FILE OutputTarget);
   void PrintTemplate(AIL_FILE OutputTarget, AIL_UINT8* CharTemplate);

   public:
      // Main inquire function
      void Inquire(AIL_ID DmrCntxId, AIL_FILE OutputTarget);
   };

// Helper class
// RAII-style output file.
class COutputTarget
   {
   AIL_FILE _OutputTarget;
   public:
      COutputTarget();
      ~COutputTarget();
      operator AIL_FILE();
   };

// Example description.
void PrintHeader()
   {
   MosPrintf(AIL_TEXT("[EXAMPLE NAME]\n")
             AIL_TEXT("DMRContextViewer\n\n")
             AIL_TEXT("[SYNOPSIS]\n")
             AIL_TEXT("This example demonstrates how to inquire the DMR context settings.\n\n")
             AIL_TEXT("[MODULES USED]\n")
             AIL_TEXT("Modules used: Application, System, Dot Matrix Reader.\n\n")

             AIL_TEXT("NOTE:\n")
             AIL_TEXT("If you don't have context ready to use,\n")
             AIL_TEXT("there is one preset context for testing purpose:\n")
             AIL_TEXT("\"Aurora Imaging Library\\##\\Images\\DmrContextViewer\\SampleDmrContextForInquiry.mdmr\"\n\n")

             AIL_TEXT("Press any key to restore a Dot Matrix Reader context from disk.\n"));

   MosGetch();
   }

// Main.
int MosMain(void)
   {
   PrintHeader();

   // Allocate the application.
   const AIL_ID AilApplication = MappAlloc(M_NULL, M_DEFAULT, M_NULL);

   // Alloc the system
   const AIL_ID AilSystem = MsysAlloc(M_DEFAULT, M_SYSTEM_HOST, M_DEFAULT, M_DEFAULT, M_NULL);

   // Interactively restore a Dot Matrix Reader context.
   MappControl(M_ERROR, M_PRINT_DISABLE);
   const AIL_ID DmrCntxId = MdmrRestore(M_INTERACTIVE, AilSystem, M_DEFAULT, M_NULL);
   MappControl(M_ERROR, M_PRINT_ENABLE);

   if (DmrCntxId != M_NULL)
      {
      // Set output to screen or text file
      COutputTarget OutputTarget;
      
      if (AIL_FILE(OutputTarget))
         {
         // Inquire DMR context
         CDMRInquirer DMRInquirer;
         DMRInquirer.Inquire(DmrCntxId, OutputTarget);
         }

      // Free DMR context
      MdmrFree(DmrCntxId);
      }
   else
      {
      MosPrintf(AIL_TEXT("\nError loading context file.\n"));
      MosPrintf(AIL_TEXT("Please make sure you have a Full license.\n"));
      MosPrintf(AIL_TEXT("Press any key to quit.\n\n"));
      MosGetch();
      }

   // Free system and application.
   MsysFree(AilSystem);
   MappFree(AilApplication);

   return 0;
   }

// CDMRSetting member function definitions.

// Function to inquire settings.
void CDMRInquirer::InquireSettings(AIL_ID DmrCntxId, AIL_FILE OutputTarget)
   {
   MosFprintf(OutputTarget, AIL_TEXT("-------------------------------------------\n")
                            AIL_TEXT("Context Settings:\n")
                            AIL_TEXT("-------------------------------------------\n"));

   // Inquiry on dot diameters
   MdmrInquire(DmrCntxId, M_DOT_DIAMETER + M_TYPE_AIL_DOUBLE, &_DotDiameter);
   if (M_DEFAULT == _DotDiameter)
      {
      MdmrInquire(DmrCntxId, M_DOT_DIAMETER + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_DotDiameter);
      MosFprintf(OutputTarget, AIL_TEXT("M_DOT_DIAMETER             = M_DEFAULT (%s)\n"), DefToStr(AIL_INT(_DotDiameter)));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_DOT_DIAMETER             = %.2f\n"), _DotDiameter);
      }

   // Inquiry on foreground values
   MdmrInquire(DmrCntxId, M_FOREGROUND_VALUE + M_TYPE_AIL_INT, &_ForegroundValue);
   if (M_DEFAULT == _ForegroundValue)
      {
      MdmrInquire(DmrCntxId, M_FOREGROUND_VALUE + M_TYPE_AIL_INT + M_DEFAULT, &_ForegroundValue);
      MosFprintf(OutputTarget, AIL_TEXT("M_FOREGROUND_VALUE         = M_DEFAULT (%s)\n"), DefToStr(_ForegroundValue));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_FOREGROUND_VALUE         = %s\n"), DefToStr(_ForegroundValue));
      }

   // Inquiry on M_ITALIC_ANGLE
   MdmrInquire(DmrCntxId, M_ITALIC_ANGLE + M_TYPE_AIL_DOUBLE, &_ItalicAngle);
   if (M_DEFAULT == _ItalicAngle)
      {
      MdmrInquire(DmrCntxId, M_ITALIC_ANGLE + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_ItalicAngle);
      MosFprintf(OutputTarget, AIL_TEXT("M_ITALIC_ANGLE             = M_DEFAULT (%.2f)\n"), _ItalicAngle);
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_ITALIC_ANGLE             = %.2f\n"), _ItalicAngle);
      }

   // Inquiry on M_ITALIC_ANGLE_MODE
   MdmrInquire(DmrCntxId, M_ITALIC_ANGLE_MODE + M_TYPE_AIL_INT, &_ItalicAngleMode);
   if (M_DEFAULT == _ItalicAngleMode)
      {
      MdmrInquire(DmrCntxId, M_ITALIC_ANGLE_MODE + M_TYPE_AIL_INT + M_DEFAULT, &_ItalicAngleMode);
      MosFprintf(OutputTarget, AIL_TEXT("M_ITALIC_ANGLE_MODE        = M_DEFAULT (%s)\n"), DefToStr(_ItalicAngleMode));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_ITALIC_ANGLE_MODE        = %s\n"), DefToStr(_ItalicAngleMode));
      }

   // Inquiry on maximum pixel intensity
   MdmrInquire(DmrCntxId, M_MAX_INTENSITY + M_TYPE_AIL_DOUBLE, &_MaxIntensity);
   if (M_DEFAULT == _MaxIntensity)
      {
      MdmrInquire(DmrCntxId, M_MAX_INTENSITY + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_MaxIntensity);
      MosFprintf(OutputTarget, AIL_TEXT("M_MAX_INTENSITY            = M_DEFAULT (%.2f)\n"), _MaxIntensity);
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_MAX_INTENSITY            = %.2f\n"), _MaxIntensity);
      }

   // Inquiry on max pixel intensity mode
   MdmrInquire(DmrCntxId, M_MAX_INTENSITY_MODE + M_TYPE_AIL_INT, &_MaxIntensityMode);
   if (M_DEFAULT == _MaxIntensityMode)
      {
      MdmrInquire(DmrCntxId, M_MAX_INTENSITY_MODE + M_TYPE_AIL_INT + M_DEFAULT, &_MaxIntensityMode);
      MosFprintf(OutputTarget, AIL_TEXT("M_MAX_INTENSITY_MODE       = M_DEFAULT (%s)\n"), DefToStr(_MaxIntensityMode));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_MAX_INTENSITY_MODE       = %s\n"), DefToStr(_MaxIntensityMode));
      }

   // Inquiry on min contrast
   MdmrInquire(DmrCntxId, M_MIN_CONTRAST + M_TYPE_AIL_INT, &_MinContrast);
   if (M_DEFAULT == _MinContrast)
      {
      MdmrInquire(DmrCntxId, M_MIN_CONTRAST + M_TYPE_AIL_INT + M_DEFAULT, &_MinContrast);
      MosFprintf(OutputTarget, AIL_TEXT("M_MIN_CONTRAST             = M_DEFAULT (%d)\n"), (long) _MinContrast);
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_MIN_CONTRAST             = %d\n"), (long) _MinContrast);
      }

   // Inquiry on min contrast mode
   MdmrInquire(DmrCntxId, M_MIN_CONTRAST_MODE + M_TYPE_AIL_INT, &_MinContrastMode);
   if (M_DEFAULT == _MinContrastMode)
      {
      MdmrInquire(DmrCntxId, M_MIN_CONTRAST_MODE + M_TYPE_AIL_INT + M_DEFAULT, &_MinContrastMode);
      MosFprintf(OutputTarget, AIL_TEXT("M_MIN_CONTRAST_MODE        = M_DEFAULT (%s)\n"), DefToStr(_MinContrastMode));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_MIN_CONTRAST_MODE        = %s\n"), DefToStr(_MinContrastMode));
      }

   // Inquiry on minimum pixel intensity
   MdmrInquire(DmrCntxId, M_MIN_INTENSITY + M_TYPE_AIL_DOUBLE, &_MinIntensity);
   if (M_DEFAULT == _MinIntensity)
      {
      MdmrInquire(DmrCntxId, M_MIN_INTENSITY + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_MinIntensity);
      MosFprintf(OutputTarget, AIL_TEXT("M_MIN_INTENSITY            = M_DEFAULT (%.2f)\n"), _MinIntensity);
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_MIN_INTENSITY            = %.2f\n"), _MinIntensity);
      }

   // Inquiry on min pixel intensity mode
   MdmrInquire(DmrCntxId, M_MIN_INTENSITY_MODE + M_TYPE_AIL_INT, &_MinIntensityMode);
   if (M_DEFAULT == _MinIntensityMode)
      {
      MdmrInquire(DmrCntxId, M_MIN_INTENSITY_MODE + M_TYPE_AIL_INT + M_DEFAULT, &_MinIntensityMode);
      MosFprintf(OutputTarget, AIL_TEXT("M_MIN_INTENSITY_MODE       = M_DEFAULT (%s)\n"), DefToStr(_MinIntensityMode));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_MIN_INTENSITY_MODE       = %s\n"), DefToStr(_MinIntensityMode));
      }

   // Inquiry on M_SPACE_SIZE_MAX
   MdmrInquire(DmrCntxId, M_SPACE_SIZE_MAX + M_TYPE_AIL_DOUBLE, &_SpaceSizeMax);
   if (M_DEFAULT == _SpaceSizeMax)
      {
      MdmrInquire(DmrCntxId, M_SPACE_SIZE_MAX + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_SpaceSizeMax);
      MosFprintf(OutputTarget, AIL_TEXT("M_SPACE_SIZE_MAX           = M_DEFAULT (%.2f)\n"), _SpaceSizeMax);
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_SPACE_SIZE_MAX           = %.2f\n"), _SpaceSizeMax);
      }

   // Inquiry on M_SPACE_SIZE_MAX_MODE
   MdmrInquire(DmrCntxId, M_SPACE_SIZE_MAX_MODE + M_TYPE_AIL_INT, &_SpaceSizeMaxMode);
   if (M_DEFAULT == _SpaceSizeMaxMode)
      {
      MdmrInquire(DmrCntxId, M_SPACE_SIZE_MAX_MODE + M_TYPE_AIL_INT + M_DEFAULT, &_SpaceSizeMaxMode);
      MosFprintf(OutputTarget, AIL_TEXT("M_SPACE_SIZE_MAX_MODE      = M_DEFAULT (%s)\n"), DefToStr(_SpaceSizeMaxMode));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_SPACE_SIZE_MAX_MODE      = %s\n"), DefToStr(_SpaceSizeMaxMode));
      }

   // Inquiry on M_SPACE_SIZE_MIN
   MdmrInquire(DmrCntxId, M_SPACE_SIZE_MIN + M_TYPE_AIL_DOUBLE, &_SpaceSizeMin);
   if (M_DEFAULT == _SpaceSizeMin)
      {
      MdmrInquire(DmrCntxId, M_SPACE_SIZE_MIN + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_SpaceSizeMin);
      MosFprintf(OutputTarget, AIL_TEXT("M_SPACE_SIZE_MIN           = M_DEFAULT (%.2f)\n"), _SpaceSizeMin);
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_SPACE_SIZE_MIN           = %.2f\n"), _SpaceSizeMin);
      }

   // Inquiry on M_SPACE_SIZE_MIN_MODE
   MdmrInquire(DmrCntxId, M_SPACE_SIZE_MIN_MODE + M_TYPE_AIL_INT, &_SpaceSizeMinMode);
   if (M_DEFAULT == _SpaceSizeMinMode)
      {
      MdmrInquire(DmrCntxId, M_SPACE_SIZE_MIN_MODE + M_TYPE_AIL_INT + M_DEFAULT, &_SpaceSizeMinMode);
      MosFprintf(OutputTarget, AIL_TEXT("M_SPACE_SIZE_MIN_MODE      = M_DEFAULT (%s)\n"), DefToStr(_SpaceSizeMinMode));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_SPACE_SIZE_MIN_MODE      = %s\n"), DefToStr(_SpaceSizeMinMode));
      }

   // Inquiry on M_STRING_ANGLE
   MdmrInquire(DmrCntxId, M_STRING_ANGLE + M_TYPE_AIL_DOUBLE, &_StringAngle);
   if (M_DEFAULT == _StringAngle)
      {
      MdmrInquire(DmrCntxId, M_STRING_ANGLE + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_StringAngle);
      MosFprintf(OutputTarget, AIL_TEXT("M_STRING_ANGLE             = M_DEFAULT (%.2f)\n"), _StringAngle);
      }
   else if (M_ACCORDING_TO_REGION == _StringAngle)
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_STRING_ANGLE             = %s\n"), DefToStr(AIL_INT(_StringAngle)));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_STRING_ANGLE             = %.2f\n"), _StringAngle);
      }

   // Inquiry on M_STRING_ANGLE_INPUT_UNITS
   MdmrInquire(DmrCntxId, M_STRING_ANGLE_INPUT_UNITS + M_TYPE_AIL_INT, &_StringAngleInputUnits);
   if (M_DEFAULT == _StringAngleInputUnits)
      {
      MdmrInquire(DmrCntxId, M_STRING_ANGLE_INPUT_UNITS + M_TYPE_AIL_INT + M_DEFAULT, &_StringAngleInputUnits);
      MosFprintf(OutputTarget, AIL_TEXT("M_STRING_ANGLE_INPUT_UNITS = M_DEFAULT (%s)\n"), DefToStr(_StringAngleInputUnits));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_STRING_ANGLE_INPUT_UNITS = %s\n"), DefToStr(_StringAngleInputUnits));
      }

   // Inquiry on M_STRING_ANGLE_MODE
   MdmrInquire(DmrCntxId, M_STRING_ANGLE_MODE + M_TYPE_AIL_INT, &_StringAngleMode);
   if (M_DEFAULT == _StringAngleMode)
      {
      MdmrInquire(DmrCntxId, M_STRING_ANGLE_MODE + M_TYPE_AIL_INT + M_DEFAULT, &_StringAngleMode);
      MosFprintf(OutputTarget, AIL_TEXT("M_STRING_ANGLE_MODE        = M_DEFAULT (%s)\n"), DefToStr(_StringAngleMode));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_STRING_ANGLE_MODE        = %s\n"), DefToStr(_StringAngleMode));
      }

   // Inquiry on the height of the rectangular region in which to read strings
   MdmrInquire(DmrCntxId, M_TEXT_BLOCK_HEIGHT + M_TYPE_AIL_DOUBLE, &_TextBlockHeight);
   if (M_DEFAULT == _TextBlockHeight)
      {
      MdmrInquire(DmrCntxId, M_TEXT_BLOCK_HEIGHT + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_TextBlockHeight);
      MosFprintf(OutputTarget, AIL_TEXT("M_TEXT_BLOCK_HEIGHT        = M_DEFAULT (%s)\n"), DefToStr(AIL_INT(_TextBlockHeight)));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_TEXT_BLOCK_HEIGHT        = %.2f\n"), _TextBlockHeight);
      }

   // Inquiry on M_TEXT_BLOCK_SIZE_MODE
   MdmrInquire(DmrCntxId, M_TEXT_BLOCK_SIZE_MODE + M_TYPE_AIL_INT, &_TextBlockSizeMode);
   if (M_DEFAULT == _TextBlockSizeMode)
      {
      MdmrInquire(DmrCntxId, M_TEXT_BLOCK_SIZE_MODE + M_TYPE_AIL_INT + M_DEFAULT, &_TextBlockSizeMode);
      MosFprintf(OutputTarget, AIL_TEXT("M_TEXT_BLOCK_SIZE_MODE     = M_DEFAULT (%s)\n"), DefToStr(_TextBlockSizeMode));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_TEXT_BLOCK_SIZE_MODE     = %s\n"), DefToStr(_TextBlockSizeMode));
      }

   // Inquiry on width of the rectangular region in which to read strings
   MdmrInquire(DmrCntxId, M_TEXT_BLOCK_WIDTH + M_TYPE_AIL_DOUBLE, &_TextBlockWidth);
   if (M_DEFAULT == _TextBlockWidth)
      {
      MdmrInquire(DmrCntxId, M_TEXT_BLOCK_WIDTH + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_TextBlockWidth);
      MosFprintf(OutputTarget, AIL_TEXT("M_TEXT_BLOCK_WIDTH         = M_DEFAULT (%s)\n"), DefToStr(AIL_INT(_TextBlockWidth)));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_TEXT_BLOCK_WIDTH         = %.2f\n"), _TextBlockWidth);
      }

   // Inquiry on number of fonts
   MdmrInquire(DmrCntxId, M_NUMBER_OF_FONTS + M_TYPE_AIL_INT, &_NbOfFont);
   MosFprintf(OutputTarget, AIL_TEXT("M_NUMBER_OF_FONTS          = %d\n"), (long) _NbOfFont);

   // Inquiry on number of string models
   _NbOfStringModels = MdmrInquire(DmrCntxId, M_NUMBER_OF_STRING_MODELS, M_NULL);
   MosFprintf(OutputTarget, AIL_TEXT("M_NUMBER_OF_STRING_MODELS  = %d\n"), (long) _NbOfStringModels);

   // Inquiry on time out
   MdmrInquire(DmrCntxId, M_TIMEOUT + M_TYPE_AIL_DOUBLE, &_TimeOut);
   if (M_DEFAULT == _TimeOut)
      {
      MdmrInquire(DmrCntxId, M_TIMEOUT + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_TimeOut);
      MosFprintf(OutputTarget, AIL_TEXT("M_TIMEOUT                  = M_DEFAULT (%.2f)\n"), _TimeOut);
      }
   else if (M_DISABLE == _TimeOut)
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_TIMEOUT                  = %s\n"), DefToStr(AIL_INT(_TimeOut)));
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("M_TIMEOUT                  = %.2f\n"), _TimeOut);
      }

   // Pause for next section
   if (AIL_STDOUT == OutputTarget)
      {
      MosPrintf(AIL_TEXT("\nPress any key to show string model info.\n\n"));
      MosGetch();
      }
   }

// Function to inquire string models
void CDMRInquirer::InquireStringModel(AIL_ID DmrCntxId, AIL_FILE OutputTarget)
   {
   if ((_NbOfStringModels == 0) && (AIL_STDOUT == OutputTarget))
      {
      MosFprintf(OutputTarget, AIL_TEXT("\nNo string models are defined. Press any key to show font info.\n\n"));
      MosGetch();
      return;
      }

   for (AIL_INT StrIndex = 0; StrIndex < _NbOfStringModels; StrIndex++)
      {
      MosFprintf(OutputTarget, AIL_TEXT("\n-------------------------------------------\n"));
      MosFprintf(OutputTarget, AIL_TEXT("String model %d settings:\n"), (long) StrIndex);
      MosFprintf(OutputTarget, AIL_TEXT("-------------------------------------------\n"));

      // Inquiry on character's acceptance level
      MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_CHAR_ACCEPTANCE + M_TYPE_AIL_DOUBLE, &_CharAcceptance);
      if (M_DEFAULT == _CharAcceptance)
         {
         MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_CHAR_ACCEPTANCE + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_CharAcceptance);
         MosFprintf(OutputTarget, AIL_TEXT("M_CHAR_ACCEPTANCE                 = M_DEFAULT (%.2f)\n"), _CharAcceptance);
         }
      else
         {
         MosFprintf(OutputTarget, AIL_TEXT("M_CHAR_ACCEPTANCE                 = %.2f\n"), _CharAcceptance);
         }

      // Inquiry on constraints for different positions of string model
      // Inquiry on number of explicitly constrained positions
      MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_NUMBER_OF_CONSTRAINED_POSITIONS + M_TYPE_AIL_INT, &_NbOfConstrainedPositions);
      MosFprintf(OutputTarget, AIL_TEXT("M_NUMBER_OF_CONSTRAINED_POSITIONS = %d\n"), (long) _NbOfConstrainedPositions);

      // Inquiry on string score acceptance level
      MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_ACCEPTANCE + M_TYPE_AIL_DOUBLE, &_StringAcceptance);
      if (M_DEFAULT == _StringAcceptance)
         {
         MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_ACCEPTANCE + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_StringAcceptance);
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_ACCEPTANCE               = M_DEFAULT (%.2f)\n"), _StringAcceptance);
         }
      else
         {
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_ACCEPTANCE               = %.2f\n"), _StringAcceptance);
         }

      // Inquiry on string certainty level
      MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_CERTAINTY + M_TYPE_AIL_DOUBLE, &_StringCertainty);
      if (M_DEFAULT == _StringCertainty)
         {
         MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_CERTAINTY + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_StringCertainty);
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_CERTAINTY                = M_DEFAULT (%.2f)\n"), _StringCertainty);
         }
      else
         {
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_CERTAINTY                = %.2f\n"), _StringCertainty);
         }

      // Inquiry on string index value
      MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_INDEX_VALUE + M_TYPE_AIL_DOUBLE, &_StringIndexValue);
      if (M_DEFAULT == _StringIndexValue)
         {
         MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_INDEX_VALUE + M_TYPE_AIL_DOUBLE + M_DEFAULT, &_StringIndexValue);
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_INDEX_VALUE              = M_DEFAULT (%s)\n"), DefToStr(AIL_INT(_StringIndexValue)));
         }
      else
         {
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_INDEX_VALUE              = %.2f\n"), _StringIndexValue);
         }

      // Inquiry on string label value
      MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_LABEL_VALUE + M_TYPE_AIL_DOUBLE, &_StringLabelValue);
      MosFprintf(OutputTarget, AIL_TEXT("M_STRING_LABEL_VALUE              = %.2f\n"), _StringLabelValue);

      // Inquiry on string rank
      MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_RANK + M_TYPE_AIL_INT, &_StringRank);
      if (M_DEFAULT == _StringRank)
         {
         MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_RANK + M_TYPE_AIL_INT + M_DEFAULT, &_StringRank);
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_RANK                     = M_DEFAULT (%d)\n"), (long) _StringRank);
         }
      else
         {
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_RANK                     = %d\n"), (long) _StringRank);
         }

      // Inquiry on maximum number of characters in string
      MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_SIZE_MAX + M_TYPE_AIL_INT, &_StringSizeMax);
      if (M_DEFAULT == _StringSizeMax)
         {
         MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_SIZE_MAX + M_TYPE_AIL_INT + M_DEFAULT, &_StringSizeMax);
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_SIZE_MAX                 = M_DEFAULT (%s)\n"), DefToStr(_StringSizeMax));
         }
      else if (M_INVALID == _StringSizeMax)
         {
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_SIZE_MAX                 = %s\n"), DefToStr(_StringSizeMax));
         }
      else
         {
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_SIZE_MAX                 = %d\n"), (long) _StringSizeMax);
         }

      // Inquiry on minimum number of characters in string
      MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_SIZE_MIN + M_TYPE_AIL_INT, &_StringSizeMin);
      if (M_DEFAULT == _StringSizeMin)
         {
         MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_STRING_SIZE_MIN + M_TYPE_AIL_INT + M_DEFAULT, &_StringSizeMin);
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_SIZE_MIN                 = M_DEFAULT (%.d)\n"), (long) _StringSizeMin);
         }
      else if (M_INVALID == _StringSizeMin)
         {
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_SIZE_MIN                 = %s\n"), DefToStr(_StringSizeMin));
         }
      else
         {
         MosFprintf(OutputTarget, AIL_TEXT("M_STRING_SIZE_MIN                 = %d\n"), (long) _StringSizeMin);
         }

      if (_NbOfConstrainedPositions)
         {
         MosFprintf(OutputTarget, AIL_TEXT("\nThe %d constraints for specific positions in string are:\n"), (long) _NbOfConstrainedPositions);
         }
      else
         {
         MosFprintf(OutputTarget, AIL_TEXT("\nThere is no constraints for specific positions in string model.\n\n"));
         }

      for (AIL_INT CIndex = 0; CIndex < _NbOfConstrainedPositions; ++CIndex)
         {
         // Inquiry on the constraint position
         AIL_INT ConstraintPosition;
         MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_POSITION_CONSTRAINED_ORDER(CIndex), M_DEFAULT, M_POSITION + M_TYPE_AIL_INT, &ConstraintPosition);
         MosFprintf(OutputTarget, AIL_TEXT("\nPosition %d: \n"), (long) ConstraintPosition);

         // Inquiry on permitted characters for this constraint position
         AIL_INT NbEntries;
         MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_POSITION_CONSTRAINED_ORDER(CIndex), M_DEFAULT, M_NUMBER_OF_PERMITTED_CHARS_ENTRIES + M_TYPE_AIL_INT, &NbEntries);
         if (NbEntries > 0)
            {
            for (AIL_INT j = 0; j<NbEntries; j++)
               {
               // Inquiry on the label of the font
               AIL_INT ConstraintFontLabel;
               MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_POSITION_CONSTRAINED_ORDER(CIndex), j, M_FONT_LABEL_VALUE + M_TYPE_AIL_INT, &ConstraintFontLabel);

               // Inquiry on the type of the constraint
               AIL_INT ConstraintType;
               MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_POSITION_CONSTRAINED_ORDER(CIndex), j, M_TYPE + M_TYPE_AIL_INT, &ConstraintType);

               // Inquiry on the char list
               AIL_STRING CharList;
               if (M_CHAR_LIST == ConstraintType)
                  {
                  MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_POSITION_CONSTRAINED_ORDER(CIndex), j, M_CHAR_LIST, CharList);
                  }

               // Print out to target the constraint info.
               PrintConstraintInfo(DmrCntxId, ConstraintType, &CharList[0], ConstraintFontLabel, OutputTarget);
               }
            }
         }

      // Inquiry on permitted character entries
      MosFprintf(OutputTarget, AIL_TEXT("\nThe implicit constraint is:\n\n"));
      AIL_INT NbEntries;
      MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, M_DEFAULT, M_NUMBER_OF_PERMITTED_CHARS_ENTRIES + M_TYPE_AIL_INT, &NbEntries);
      if (NbEntries > 0)
         {
         for (AIL_INT j = 0; j < NbEntries; j++)
            {
            // Inquiry on label of the font
            AIL_INT ConstraintFontLabel;
            MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, j, M_FONT_LABEL_VALUE + M_TYPE_AIL_INT, &ConstraintFontLabel);

            // Inquiry on the type of the constraint
            AIL_INT ConstraintType;
            MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, j, M_TYPE + M_TYPE_AIL_INT, &ConstraintType);

            // Inquiry on the char list
            AIL_STRING CharList;
            if (M_CHAR_LIST == ConstraintType)
               {
               MdmrInquireStringModel(DmrCntxId, M_STRING_INDEX(StrIndex), M_DEFAULT, j, M_CHAR_LIST, CharList);
               }

            // Print out to target the constraint info.
            PrintConstraintInfo(DmrCntxId, ConstraintType, &CharList[0], ConstraintFontLabel, OutputTarget);
            }
         }
      else
         {
         MosFprintf(OutputTarget, AIL_TEXT("Any character from any font is permitted (default behavior).\n"));
         }
      }

   if (AIL_STDOUT == OutputTarget)
      {
      MosFprintf(OutputTarget, AIL_TEXT("\nPress any key to show font info.\n\n"));
      MosGetch();
      }
   }

// Function to inquire and print fonts.
void CDMRInquirer::InquireAndPrintFont(AIL_ID DmrCntxId, AIL_FILE OutputTarget)
   {
   if (_NbOfFont == 0)
      {
      MosFprintf(OutputTarget, AIL_TEXT("\nNo fonts are defined. Press any key to continue.\n\n"));
      return;
      }

   for (AIL_INT FontIndex = 0; FontIndex < _NbOfFont; FontIndex++)
      {
      MosFprintf(OutputTarget, AIL_TEXT("\n-------------------------------------------\n"));
      MosFprintf(OutputTarget, AIL_TEXT("Font Settings:\n"));
      MosFprintf(OutputTarget, AIL_TEXT("-------------------------------------------\n\n"));

      //Inquiry on font label
      MdmrInquireFont(DmrCntxId, M_FONT_INDEX(FontIndex), M_DEFAULT, M_NULL, M_FONT_LABEL_VALUE + M_TYPE_AIL_INT, &_FontLabel);
      MosFprintf(OutputTarget, AIL_TEXT("M_FONT_LABEL_VALUE   = %d\n"), (long) _FontLabel);

      //Inquiry on the total number of the characters.
      MdmrInquireFont(DmrCntxId, M_FONT_INDEX(FontIndex), M_DEFAULT, M_NULL, M_NUMBER_OF_CHARS + M_TYPE_AIL_INT, &_NbOfChars);
      MosFprintf(OutputTarget, AIL_TEXT("M_NUMBER_OF_CHARS    = %d\n"), (long) _NbOfChars);

      //Inquiry on the column and row number of the characters.
      MdmrInquireFont(DmrCntxId, M_FONT_INDEX(FontIndex), M_DEFAULT, M_NULL, M_FONT_SIZE_COLUMNS + M_TYPE_AIL_INT, &_FontSizeColumns);
      if (_FontSizeColumns == M_DEFAULT)
         {
         MdmrInquireFont(DmrCntxId, M_FONT_INDEX(FontIndex), M_DEFAULT, M_NULL, M_FONT_SIZE_COLUMNS + M_DEFAULT + M_TYPE_AIL_INT, &_FontSizeColumns);
         MosFprintf(OutputTarget, AIL_TEXT("M_FONT_SIZE_COLUMNS  = M_DEFAULT (%d)\n"), (long) _FontSizeColumns);
         }
      else
         {
         MosFprintf(OutputTarget, AIL_TEXT("M_FONT_SIZE_COLUMNS  = %d\n"), (long) _FontSizeColumns);
         }

      MdmrInquireFont(DmrCntxId, M_FONT_INDEX(FontIndex), M_DEFAULT, M_NULL, M_FONT_SIZE_ROWS + M_TYPE_AIL_INT, &_FontSizeRows);
      if (_FontSizeRows == M_DEFAULT)
         {
         MdmrInquireFont(DmrCntxId, M_FONT_INDEX(FontIndex), M_DEFAULT, M_NULL, M_FONT_SIZE_ROWS + M_DEFAULT + M_TYPE_AIL_INT, &_FontSizeRows);
         MosFprintf(OutputTarget, AIL_TEXT("M_FONT_SIZE_ROWS     = M_DEFAULT (%d)\n"), (long) _FontSizeRows);
         }
      else
         {
         MosFprintf(OutputTarget, AIL_TEXT("M_FONT_SIZE_ROWS     = %d\n"), (long) _FontSizeRows);
         }

      // Inquiry on template size
      MdmrInquireFont(DmrCntxId, M_FONT_INDEX(FontIndex), M_DEFAULT, M_NULL, M_FONT_SIZE_TEMPLATE + M_TYPE_AIL_INT, &_FontSizeTemplate);
      MosFprintf(OutputTarget, AIL_TEXT("M_FONT_SIZE_TEMPLATE = %d\n\n"), (long) _FontSizeTemplate);

      // Inquiry on font character
      for (AIL_INT i = 0; i < _NbOfChars; i++)
         {
         // Inquire the length of the character name, including the terminating null character.
         AIL_STRING CharName;
         MdmrInquireFont(DmrCntxId, M_FONT_INDEX(FontIndex), i, M_NULL, M_CHAR_NAME + M_HEX_UTF16_FOR_NON_BASIC_LATIN, CharName);

         // Inquiry on the character template.
         std::vector<AIL_UINT8> CharTemplate;
         MdmrInquireFont(DmrCntxId, M_FONT_INDEX(FontIndex), i, M_NULL, M_CHAR_TEMPLATE, CharTemplate);

         //Print out each character in the following format:
         MosFprintf   (OutputTarget, AIL_TEXT("Char name = %s\n\n"), &CharName[0]);
         PrintTemplate(OutputTarget, &CharTemplate[0]);
         }
      }
   }

// Function to inquire DMR context.
void CDMRInquirer::Inquire(AIL_ID DmrCntxId, AIL_FILE OutputTarget)
   {
   // Inquire the context settings.
   InquireSettings(DmrCntxId, OutputTarget);

   // Inquire the string models info.
   InquireStringModel(DmrCntxId, OutputTarget);

   // Inquire the font info.
   InquireAndPrintFont(DmrCntxId, OutputTarget);
   }

// Function to output model constraint information.
void CDMRInquirer::PrintConstraintInfo(AIL_ID DmrCntxId, AIL_INT ConstraintType, AIL_CONST_TEXT_PTR CharListPtr, AIL_INT ConstraintFontLabel, AIL_FILE OutputTarget)
   {
   std::basic_stringstream<AIL_TEXT_CHAR> FontLabel;

   if (M_ANY == ConstraintFontLabel)
      {
      FontLabel << AIL_TEXT("M_ANY");
      }
   else
      {
      FontLabel << ConstraintFontLabel;
      }

   if (M_CHAR_LIST == ConstraintType)
      {
      MosFprintf(OutputTarget, AIL_TEXT("\"%s\" from font %s\n"), CharListPtr, FontLabel.str().c_str());
      }
   else
      {
      MosFprintf(OutputTarget, AIL_TEXT("%s from font %s\n"), DefToStr(ConstraintType), FontLabel.str().c_str());
      }
   }

// Function to translate the definitions of the returned parameters to strings.
AIL_CONST_TEXT_PTR CDMRInquirer::DefToStr(AIL_INT TheDef)
   {
   switch (TheDef)
      {
      case M_ACCORDING_TO_REGION: return AIL_TEXT("M_ACCORDING_TO_REGION");
      case M_ANGLE:               return AIL_TEXT("M_ANGLE");
      case M_ANY:                 return AIL_TEXT("M_ANY");
      case M_AUTO:                return AIL_TEXT("M_AUTO");
      case M_CHAR_WIDTH_FACTOR:   return AIL_TEXT("M_CHAR_WIDTH_FACTOR");
      case M_DEFAULT:             return AIL_TEXT("M_DEFAULT");
      case M_DIGITS:              return AIL_TEXT("M_DIGITS");
      case M_DISABLE:             return AIL_TEXT("M_DISABLE");
      case M_ENABLE:              return AIL_TEXT("M_ENABLE");
      case M_FALSE:               return AIL_TEXT("M_FALSE");
      case M_FOREGROUND_BLACK:    return AIL_TEXT("M_FOREGROUND_BLACK");
      case M_FOREGROUND_WHITE:    return AIL_TEXT("M_FOREGROUND_WHITE");
      case M_INVALID:             return AIL_TEXT("M_INVALID");
      case M_LETTERS:             return AIL_TEXT("M_LETTERS");
      case M_LETTERS_LOWERCASE:   return AIL_TEXT("M_LETTERS_LOWERCASE");
      case M_LETTERS_UPPERCASE:   return AIL_TEXT("M_LETTERS_UPPERCASE");
      case M_ORIENTATION:         return AIL_TEXT("M_ORIENTATION");
      case M_PIXEL:               return AIL_TEXT("M_PIXEL");
      case M_SPACE:               return AIL_TEXT("M_SPACE");
      case M_USER_DEFINED:        return AIL_TEXT("M_USER_DEFINED");
      case M_WORLD:               return AIL_TEXT("M_WORLD");
      default:                    return AIL_TEXT("UNKNOWN");
      }
   }

// Function to print the font to output or a text file.
void CDMRInquirer::PrintTemplate(AIL_FILE OutputTarget, AIL_UINT8* CharTemplate)
   {
   // Note:
   //                      00 00 FF 00 00                         *
   //                      00 FF 00 FF 00                      *     *
   //      Print to file   FF 00 00 00 FF    or to screen   *           *
   //     -------------->  FF 00 00 00 FF   ------------->  *           *
   //                      FF FF FF FF FF                   *  *  *  *  *
   //                      FF 00 00 00 FF                   *           *
   //                      FF 00 00 00 FF                   *           *
   //
   for (AIL_INT RowIndex = 0; RowIndex < _FontSizeRows; RowIndex++)
      {
      for (AIL_INT ColIndex = 0; ColIndex < _FontSizeColumns; ColIndex++)
         {
         if (AIL_STDOUT == OutputTarget)
            {
            MosFprintf(OutputTarget, AIL_TEXT("%s "), CharTemplate[RowIndex*_FontSizeColumns + ColIndex] == 0 ? AIL_TEXT(" ") : AIL_TEXT("*"));
            }
         else
            {
            MosFprintf(OutputTarget, AIL_TEXT("%s "), CharTemplate[RowIndex*_FontSizeColumns + ColIndex] == 0 ? AIL_TEXT("00") : AIL_TEXT("FF"));
            }
         }
      MosFprintf(OutputTarget, AIL_TEXT("\n"));
      }
   MosFprintf(OutputTarget, (AIL_TEXT("\n\n")));
   }

// COutputTarget member function definitions

// Open output file to screen or text file.
COutputTarget::COutputTarget()
   {
   // Let user choose to print or save the context content to a text file.
   AIL_INT ch;
   do
      {
      MosPrintf(
         AIL_TEXT("Press <1> to print the context content to screen.\n")
         AIL_TEXT("Press <2> to save the context content to a text file.\n\n"));
      ch = MosGetch();
      } while(ch != '1' && ch != '2');

      if(ch == '1')
         {
         _OutputTarget = AIL_STDOUT;
         }
      else
         {
         _OutputTarget = MosFopen(OUTPUT_FILE, AIL_TEXT("w"));
         if(_OutputTarget == M_NULL)
            {
            MosPrintf(AIL_TEXT("File cannot be created.\n"));
            }
         }
   }

// Close output file.
COutputTarget::~COutputTarget()
   {
   if(_OutputTarget && AIL_STDOUT != _OutputTarget)
      {
      MosFclose(_OutputTarget);
      MosPrintf(AIL_TEXT("MdmrContext.txt has been saved in the temp folder.\n"));
      }

   MosPrintf(AIL_TEXT("\nPress any key to finish.\n\n"));
   MosGetch();
   }

// Type cast to AIL_FILE
COutputTarget::operator AIL_FILE()
   {
   return _OutputTarget;
   }
