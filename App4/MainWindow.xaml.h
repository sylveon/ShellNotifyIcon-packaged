#pragma once

#include "MainWindow.g.h"

namespace winrt::App4::implementation
{
    struct MainWindow : MainWindowT<MainWindow>
    {
        void InitializeComponent();
        void Button_Click(winrt::Windows::Foundation::IInspectable const& sender, winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

    private:
        NOTIFYICONDATA m_icon;
    };
}

namespace winrt::App4::factory_implementation
{
    struct MainWindow : MainWindowT<MainWindow, implementation::MainWindow>
    {
    };
}
