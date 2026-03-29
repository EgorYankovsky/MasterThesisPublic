using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;


using OpenTK.Graphics.OpenGL;
//using OpenTK.Graphics.OpenGL4;
using OpenTK.Windowing.Common;
using OpenTK.Wpf;
using OpenTK.Windowing.Desktop;
using OpenTK.Windowing.GraphicsLibraryFramework;

using YourNamespaceHere;

namespace Desktop;

/// <summary>
/// Interaction logic for MainWindow.xaml
/// </summary>
public partial class MainWindow : System.Windows.Window
{
    public MainWindow()
    {
        InitializeComponent();

        // 1. Настройки контекста OpenGL (например, версия 3.3)
        var settings = new GLWpfControlSettings
        {
            MajorVersion = 3,
            MinorVersion = 3,
            RenderContinuously = true // Автоматически перерисовывать каждый кадр
        };

        // 2. Запуск контрола с этими настройками
        glControl.Start(settings);

    }

    private void glControl_Ready()
    {
        GL.ClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        // Здесь можно загрузить шейдеры, текстуры и т.д.
    }

        // Событие рендеринга. Вызывается каждый кадр (если RenderContinuously = true)
    private void glControl_Render(TimeSpan delta)
    {
        GL.Clear(ClearBufferMask.ColorBufferBit | ClearBufferMask.DepthBufferBit);
        
        // --- ВАШ КОД ОТРИСОВКИ ---
        // Например, нарисовать треугольник
        
        
        GL.Begin(PrimitiveType.Triangles);
        GL.Vertex2(-0.5f, -0.5f);
        GL.Vertex2( 0.5f, -0.5f);
        GL.Vertex2( 0.0f,  0.5f);
        GL.End();
    }
}