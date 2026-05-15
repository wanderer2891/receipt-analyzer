#include <iostream>

#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
int main()
{
    // Create OCR engine
    tesseract::TessBaseAPI ocr;

    // IMPORTANT:
    // Adjust this path to YOUR vcpkg install location
    const char* tessdataPath =
        "C:/dev/vcpkg/installed/x64-windows/share/tessdata";

    // Initialize English OCR
    if( ocr.Init( tessdataPath, "eng" ) )
    {
        std::cerr << "Failed to initialize Tesseract.\n";
        return -1;
    }

    // Load image
    Pix* image = pixRead( "scan.png" );

    if( !image )
    {
        std::cerr << "Failed to load image.\n";
        return -1;
    }

    // Send image to Tesseract
    ocr.SetImage( image );

    // Run OCR
    char* extractedText = ocr.GetUTF8Text();

    if( extractedText )
    {
        std::cout << "===== OCR RESULT =====\n\n";
        std::cout << extractedText << "\n";

        delete[] extractedText;
    }
    else
    {
        std::cerr << "OCR failed.\n";
    }

    // Cleanup
    pixDestroy( &image );

    return 0;
}