#include "pch.h"
#include "MainWindow.xaml.h"
#if __has_include("MainWindow.g.cpp")
#include "MainWindow.g.cpp"
#endif

#include <microsoft.ui.xaml.window.h>

using namespace winrt;
using namespace Microsoft::UI::Xaml;

void winrt::App4::implementation::MainWindow::InitializeComponent()
{
	MainWindowT::InitializeComponent();

	HWND window{};
	winrt::check_hresult(m_inner.as<IWindowNative>()->get_WindowHandle(&window));

	m_icon = {
		.cbSize = sizeof(m_icon),
		.hWnd = window,
		.uID = 45678908,
		.uFlags = NIF_MESSAGE | NIF_TIP | NIF_SHOWTIP | NIF_ICON,
		.uCallbackMessage = 0xbeef,
		.hIcon = ExtractIcon(nullptr, L"shell32.dll", 130),
		.szTip = L"test_app",
		.uVersion = NOTIFYICON_VERSION_4
	};

	Shell_NotifyIcon(NIM_ADD, &m_icon);
	Shell_NotifyIcon(NIM_SETVERSION, &m_icon);
}

void winrt::App4::implementation::MainWindow::Button_Click(winrt::Windows::Foundation::IInspectable const& sender, winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
{
	auto icon = m_icon;
	icon.uFlags |= NIF_INFO;
	icon.dwInfoFlags = NIIF_INFO;
	wcscpy_s(icon.szInfo, L"test_app");
	wcscpy_s(icon.szInfoTitle, L"test_app");

	BOOL result = Shell_NotifyIcon(NIM_MODIFY, &icon);
}
