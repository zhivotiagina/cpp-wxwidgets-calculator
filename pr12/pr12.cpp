#include <wx/wx.h>
#include <wx/textctrl.h>
#include <wx/sizer.h>

class MyFrame : public wxFrame
{
public:
    MyFrame() : wxFrame(NULL, wxID_ANY, "Калькулятор на wxWidgets", wxDefaultPosition, wxSize(400, 300))
    {
        wxPanel* panel = new wxPanel(this, wxID_ANY);

        wxBoxSizer* vbox = new wxBoxSizer(wxVERTICAL);

        wxStaticText* label1 = new wxStaticText(panel, wxID_ANY, "Введите первое число:");
        txtNum1 = new wxTextCtrl(panel, wxID_ANY);

        wxStaticText* label2 = new wxStaticText(panel, wxID_ANY, "Введите второе число:");
        txtNum2 = new wxTextCtrl(panel, wxID_ANY);

        wxBoxSizer* hboxButtons = new wxBoxSizer(wxHORIZONTAL);

        wxButton* btnAdd = new wxButton(panel, wxID_ANY, "Сложить");
        wxButton* btnSub = new wxButton(panel, wxID_ANY, "Вычесть");
        wxButton* btnMul = new wxButton(panel, wxID_ANY, "Умножить");
        wxButton* btnDiv = new wxButton(panel, wxID_ANY, "Разделить");

        hboxButtons->Add(btnAdd, 1, wxALL, 5);
        hboxButtons->Add(btnSub, 1, wxALL, 5);
        hboxButtons->Add(btnMul, 1, wxALL, 5);
        hboxButtons->Add(btnDiv, 1, wxALL, 5);

        wxStaticText* labelResult = new wxStaticText(panel, wxID_ANY, "Результат:");
        txtResult = new wxTextCtrl(panel, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_READONLY);

        vbox->Add(label1, 0, wxALL, 5);
        vbox->Add(txtNum1, 0, wxEXPAND | wxALL, 5);
        vbox->Add(label2, 0, wxALL, 5);
        vbox->Add(txtNum2, 0, wxEXPAND | wxALL, 5);
        vbox->Add(hboxButtons, 0, wxEXPAND | wxALL, 5);
        vbox->Add(labelResult, 0, wxALL, 5);
        vbox->Add(txtResult, 0, wxEXPAND | wxALL, 5);

        panel->SetSizer(vbox);

        btnAdd->Bind(wxEVT_BUTTON, &MyFrame::OnAdd, this);
        btnSub->Bind(wxEVT_BUTTON, &MyFrame::OnSub, this);
        btnMul->Bind(wxEVT_BUTTON, &MyFrame::OnMul, this);
        btnDiv->Bind(wxEVT_BUTTON, &MyFrame::OnDiv, this);
    }

private:
    wxTextCtrl* txtNum1;
    wxTextCtrl* txtNum2;
    wxTextCtrl* txtResult;

    bool GetNumbers(double& a, double& b)
    {
        if (!txtNum1->GetValue().ToDouble(&a) || !txtNum2->GetValue().ToDouble(&b))
        {
            wxMessageBox("Введите корректные числа!", "Ошибка", wxOK | wxICON_ERROR);
            return false;
        }
        return true;
    }

    void OnAdd(wxCommandEvent&)
    {
        double a, b;
        if (GetNumbers(a, b))
            txtResult->SetValue(wxString::Format("%.2f", a + b));
    }

    void OnSub(wxCommandEvent&)
    {
        double a, b;
        if (GetNumbers(a, b))
            txtResult->SetValue(wxString::Format("%.2f", a - b));
    }

    void OnMul(wxCommandEvent&)
    {
        double a, b;
        if (GetNumbers(a, b))
            txtResult->SetValue(wxString::Format("%.2f", a * b));
    }

    void OnDiv(wxCommandEvent&)
    {
        double a, b;
        if (GetNumbers(a, b))
        {
            if (b == 0)
            {
                wxMessageBox("Деление на ноль невозможно!", "Ошибка", wxOK | wxICON_ERROR);
                return;
            }
            txtResult->SetValue(wxString::Format("%.2f", a / b));
        }
    }
};

class MyApp : public wxApp
{
public:
    virtual bool OnInit()
    {
        MyFrame* frame = new MyFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(MyApp);