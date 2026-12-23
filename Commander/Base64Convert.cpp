#include "stdafx.h"

#include "Commander.h"
#include "Base64Convert.h"
#include "MiscUtils.h"

namespace Commander
{
	//
	// Convertor initialization
	//
	void CBase64Convert::onInit()
	{
		CheckRadioButton( _hDlg, IDC_BASE64_RB_DECODE, IDC_BASE64_RB_ENCODE, IDC_BASE64_RB_DECODE );
		EnableWindow( GetDlgItem( _hDlg, IDOK ), FALSE );
		
		_isEncode = false;

		updateGuiStatus();
		show();
	}

	//
	// Convert string when Ok button pressed
	//
	bool CBase64Convert::onOk()
	{
		std::wstring strInput;
		if( MiscUtils::getWindowText( GetDlgItem( _hDlg, IDE_BASE64_INPUT ), strInput ) )
		{
			auto str = StringUtils::convert2A( strInput );

			switch( MiscUtils::getCheckedRadio( _hDlg, { IDC_BASE64_RB_DECODE, IDC_BASE64_RB_ENCODE } ) )
			{
			case IDC_BASE64_RB_DECODE:
				sanitizeString( str );
				decodeString( str );
				break;
			case IDC_BASE64_RB_ENCODE:
				encodeString( str );
				break;
			default:
				break;
			}
		}

		return false;
	}

	bool CBase64Convert::onClose()
	{
		return true;
	}

	/*void CBase64Convert::reverseString()
	{
		if( !_isEncode )
		{
			std::wstring str;
			HWND hEdit = GetDlgItem( _hDlg, _isEncode ? IDE_BASE64_INPUT : IDE_BASE64_RESULT );
			MiscUtils::getWindowText( hEdit, str );

			std::reverse( str.begin(), str.end() );

			SetWindowText( hEdit, str.c_str() );
		}
	}*/

	void CBase64Convert::updateGuiStatus()
	{
		EnableWindow( GetDlgItem( _hDlg, IDC_BASE64_REVERSE ), !_isEncode );
		SetDlgItemText( _hDlg, IDOK, _isEncode ? L"En&code" : L"De&code" );
	}

	void CBase64Convert::decodeString( const std::string& str )
	{
		auto res = StringUtils::base64Decode( reinterpret_cast<const unsigned char*>( str.c_str() ), str.length() );

		if( IsDlgButtonChecked( _hDlg, IDC_BASE64_REVERSE ) == BST_CHECKED )
			std::reverse( res.begin(), res.end() );

		SetDlgItemText( _hDlg, IDE_BASE64_RESULT, StringUtils::convert2W( res ).c_str() );
	}

	void CBase64Convert::encodeString( const std::string& str )
	{
		auto res = StringUtils::base64Encode( reinterpret_cast<const unsigned char*>( str.c_str() ), str.length() );

		SetDlgItemText( _hDlg, IDE_BASE64_RESULT, StringUtils::convert2W( res ).c_str() );
	}

	void CBase64Convert::sanitizeString( std::string& str )
	{
		if( ( str.length() % 4 ) != 0 ) // add padding
		{
			for( size_t i = ( 4 - str.length() % 4 ); i > 0; i-- )
				str += '=';

			SetDlgItemText( _hDlg, IDE_BASE64_INPUT, StringUtils::convert2W( str ).c_str() );
		}
	}

	//
	// Message handler for text input box
	//
	INT_PTR CALLBACK CBase64Convert::dialogProc( UINT message, WPARAM wParam, LPARAM lParam )
	{
		switch( message )
		{
		case WM_COMMAND:
			switch( LOWORD( wParam ) )
			{
			case IDE_BASE64_INPUT:
				if( HIWORD( wParam ) == EN_CHANGE )
					EnableWindow( GetDlgItem( _hDlg, IDOK ), GetWindowTextLength( GetDlgItem( _hDlg, IDE_BASE64_INPUT ) ) != 0 );
				break;
			case IDC_BASE64_REVERSE:
				//reverseString();
				break;
			case IDC_BASE64_RB_DECODE:
				_isEncode = false;
				updateGuiStatus();
				break;
			case IDC_BASE64_RB_ENCODE:
				_isEncode = true;
				updateGuiStatus();
				break;
			default:
				break;
			}
			break;
		}

		return (INT_PTR)false;
	}
}
