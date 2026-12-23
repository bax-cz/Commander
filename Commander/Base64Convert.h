#pragma once

#include "BaseDialog.h"

namespace Commander
{
	class CBase64Convert : public CBaseDialog
	{
	public:
		static const UINT resouceIdTemplate = IDD_BASE64CONVERT;

	public:
		virtual void onInit() override;
		virtual bool onOk() override;
		virtual bool onClose() override;

		virtual INT_PTR CALLBACK dialogProc( UINT message, WPARAM wParam, LPARAM lParam ) override;

	private:
		void decodeString( const std::string& str );
		void encodeString( const std::string& str );

		void sanitizeString( std::string& str );
		void updateGuiStatus();
		//void reverseString();

	private:
		bool _isEncode;
	};
}
