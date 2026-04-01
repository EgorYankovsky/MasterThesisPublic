using System;
using System.Text.RegularExpressions;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;

namespace Desktop.UserControls.InputViews;

public partial class SyntheticInputView : UserControl
{
    private static readonly Regex _regex = new(@"^-?\d*(\.\d*)?$");
    
    private static readonly Regex _positiveRegex = new(@"^\d*(\.\d*)?$");

    public SyntheticInputView()
    {
        InitializeComponent();
    }

    private void NumberOnly_Pasting(object sender, DataObjectPastingEventArgs e)
    {
        if (e.DataObject.GetDataPresent(typeof(string)))
        {
            string text = (string)e.DataObject.GetData(typeof(string));
            if (!_regex.IsMatch(text))
            {
                e.CancelCommand();
            }
        }
        else
        {
            e.CancelCommand();
        }
    }
}