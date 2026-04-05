from manim import * 
import numpy as np

class Start(Scene):
    def construct(self):
        text1 = Text("****高中")
        text2 = Text("高**班")
        text3 = Text("**")
        texts = VGroup(text1, text2, text3).arrange(DOWN)
        self.play(Write(texts),run_time=3)
        self.wait(3)
        
        
class Transfor(Scene):
    def construct(self):
        text=Text("Wait a few minutes")
        self.play(Write(text),run_time=2)
        self.wait(2)
        
        
class Introduce(Scene):
    def construct(self):
        text=Text("Material")
        self.play(Write(text),run_time=2)
        self.wait(2)
        self.play(FadeOut(text))
        
        text=Text("A bottle").to_edge(UP)
        self.play(Write(text))
        self.wait()
        self.play(FadeOut(text))
        
        bottle_body = Rectangle(
            width=3,
            height=4,
            stroke_width=4,
            stroke_color=RED,
            fill_opacity=0
        ).round_corners(0.3)
        bottle_neck = Rectangle(width=1.5, height=0.75,stroke_width=4, stroke_color=RED,fill_opacity=0)
        bottle_neck.next_to(bottle_body, UP, buff=0)
        bottle = VGroup(bottle_body, bottle_neck)
        self.play(DrawBorderThenFill(bottle))

        
        text=Text("Hot water").to_edge(UP)
        self.play(Write(text))
        self.wait()
        self.play(FadeOut(text))
        
        # 向左移动2个单位的动画
        self.play(
            # 将圆向左移动2个单位
            bottle.animate.shift(LEFT * 3.5),
            run_time=2  # 动画运行时间
        )
        self.wait() 
        
        
        bottle_body2 = Rectangle(
            width=3,
            height=4,
            stroke_width=4,
            stroke_color=RED,
            fill_color=BLUE,
            fill_opacity=0.75
        ).round_corners(0.3)
        bottle_neck2 = Rectangle(width=1.5, height=0.75,stroke_width=4, stroke_color=RED,fill_opacity=0)
        bottle_neck2.next_to(bottle_body2, UP, buff=0)
        bottle2 = VGroup(bottle_body2, bottle_neck2)
        text=Text("hot water").scale(0.6)
        self.play(DrawBorderThenFill(bottle2),Write(text),run_time=2)
        
        
        text2=Text("An egg").to_edge(UP)
        self.play(Write(text2))
        self.wait()
        self.play(FadeOut(text2))
        self.play(
            # 将圆向左移动2个单位
            bottle2.animate.shift(RIGHT * 3.5),
            text.animate.shift(RIGHT * 3.5),
            run_time=2  # 动画运行时间
        )
        self.wait() 
        
        ellipse = Ellipse(width=1.5,stroke_width=4, height=2,color=YELLOW)
        self.play(DrawBorderThenFill(ellipse))
        self.wait(3)
        
class ExplainAirPressure(Scene):
    def construct(self):
        title = Text("Explanation").scale(1.5)
        self.play(Write(title))
        self.wait()
        self.play(FadeOut(title))
        self.wait()

        bottle_body = Rectangle(
            width=3,
            height=4,
            stroke_width=4,
            stroke_color=RED,
            fill_opacity=0
        ).round_corners(0.3)
        bottle_neck = Rectangle(width=1.5, height=0.75,stroke_width=4, stroke_color=RED,fill_opacity=0)
        bottle_neck.next_to(bottle_body, UP, buff=0)
        bottle = VGroup(bottle_body, bottle_neck)
        self.play(DrawBorderThenFill(bottle))
        
        # 填充矩形
        self.play(bottle_body.animate.set_fill(BLUE, opacity=0.75))
        text=Text("hot water").scale(0.6)
        self.play(Write(text))
        self.wait()
        self.play(FadeOut(text))
        self.play(bottle_body.animate.set_fill(BLUE, opacity=0))
        dots =[]
        for i in range(30):
            dots.append(Dot(np.array([np.random.uniform(-1.4, 1.4),np.random.uniform(-1.9, 1.9),0])))
        # 添加点到矩形中
        self.play(*[GrowFromCenter(dot) for dot in dots], run_time=2)       
        
        animations = [FadeOut(dots[i]) for i in range(15)]
        self.play(*animations,run_time=2)
        text=Text("As heat expands \nand cold contracts\n, some air molecules\nescape from the bottle").to_corner(UL).scale(0.75)
        self.play(Write(text))
        self.wait(8)
        
        self.play(FadeOut(text))
        animations = [FadeOut(dots[i]) for i in range(15, 30)]
        self.play(*animations,run_time=2)
        
        # 向左移动2个单位的动画
        self.play(
            # 将圆向左移动2个单位
            bottle.animate.shift(LEFT * 3),
            run_time=2  # 动画运行时间
        )
        self.wait() 
        
        ellipse = Ellipse(width=1.5,stroke_width=4, height=2,color=YELLOW)
        self.play(DrawBorderThenFill(ellipse))
        self.play(
            ellipse.animate.move_to(bottle_neck.get_center()),
            run_time=2  # 动画运行时间
        ) 
        text=Text("Atmospheric pressure is\ngreater than the \npressure inside the \nbottle, and the egg \nis under pressure \nfrom the air").to_edge(RIGHT).scale(0.75)
        self.play(Write(text))
        self.wait(9.5)
        self.play(FadeOut(text))
        
        # 获取椭圆中心的坐标
        center_of_ellipse = ellipse.get_center()
        # 创建一个向下指的箭头
        arrow = Arrow(
            start=center_of_ellipse,
            end=center_of_ellipse + DOWN*2,
            buff=0
        )
        self.play(DrawBorderThenFill(arrow))
        self.wait()
        self.play(FadeOut(arrow))
        
        self.play(ellipse.animate.shift(DOWN*3.35),run_time=2)
        text=Text("The egg dropped").to_edge(RIGHT).scale(0.75)
        self.play(Write(text))
        self.wait(2.5)
        
        self.play(FadeOut(bottle),FadeOut(ellipse),FadeOut(text),run_time=2)
        
        text=Text("Conclusion")
        self.play(Write(text))
        self.wait()
        self.play(FadeOut(text))
        text1 = Text("After the experiment,I can draw the ")
        text2 = Text("conclusion that air pressure indeed ")
        text3 = Text("existd and it is very powerful. It is")
        text4 = Text(" the force of the air that pushed the ")
        text5 = Text("egg into the bottle")
        texts = VGroup(text1, text2, text3,text4,text5).arrange(DOWN)
        self.play(Write(texts),run_time=3)
        self.wait(13)
