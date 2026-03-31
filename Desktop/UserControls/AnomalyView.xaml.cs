using OpenTK.Graphics.OpenGL;
//using OpenTK.Graphics.OpenGL4;
using OpenTK.Windowing.Common;
using OpenTK.Wpf;
using OpenTK.Windowing.Desktop;
using OpenTK.Windowing.GraphicsLibraryFramework;

namespace Desktop.UserControls;

public partial class AnomalyView : System.Windows.Controls.UserControl
{
    public AnomalyView()
    {
        InitializeComponent();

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