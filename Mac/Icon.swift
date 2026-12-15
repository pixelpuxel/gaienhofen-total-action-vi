import AppKit
let path = URL(fileURLWithPath:"Mac/Build/Seefahrt.iconset")
try FileManager.default.createDirectory(at:path,withIntermediateDirectories:true)
func color(_ n:Int) -> NSColor {
    return NSColor(srgbRed:CGFloat(n>>16)/255,green:CGFloat((n>>8)&255)/255,blue:CGFloat(n&255)/255,alpha:1)
}
func rect(_ x:Int,_ y:Int,_ w:Int,_ h:Int,_ c:Int){
    color(c).setFill();NSBezierPath(rect:NSRect(x:x,y:y,width:w,height:h)).fill()
}
func poly(_ xy:[(Int,Int)],_ c:Int){
    let shape=NSBezierPath()
    for (i,p) in xy.enumerated(){
        let q=NSPoint(x:p.0,y:p.1)
        if i==0 {shape.move(to:q)} else {shape.line(to:q)}
    }
    shape.close();color(c).setFill();shape.fill()
}
for base in [16,32,128,256,512] {
    for scale in [1,2]{
        let side=base*scale
        let image=NSBitmapImageRep(bitmapDataPlanes:nil,pixelsWide:side,pixelsHigh:side,bitsPerSample:8,samplesPerPixel:4,hasAlpha:true,isPlanar:false,colorSpaceName:.deviceRGB,bytesPerRow:0,bitsPerPixel:0)!
        NSGraphicsContext.saveGraphicsState()
        NSGraphicsContext.current=NSGraphicsContext(bitmapImageRep:image)
        let s=CGFloat(side)/1024
        NSGraphicsContext.current!.cgContext.scaleBy(x:s,y:s)
        let border=NSBezierPath(roundedRect:NSRect(x:72,y:72,width:880,height:880),xRadius:192,yRadius:192)
        border.addClip()
        NSGradient(starting:color(0x10243d),ending:color(0x227985))!.draw(in:border,angle:-75)
        color(0xffbe42).setFill();NSBezierPath(ovalIn:NSRect(x:507,y:491,width:312,height:312)).fill()
        poly([(235,306),(235,585),(432,773),(628,585),(628,306)],0xfff1cc)
        poly([(628,306),(628,585),(799,545),(799,306)],0xf2ab61)
        poly([(185,563),(431,812),(684,563),(614,563),(432,742),(255,563)],0xff683a)
        for x in [295,405,515]{for y in [367,491]{rect(x,y,54,78,0x18394a)}}
        rect(405,617,54,64,0x18394a)
        for x in [652,727]{for y in [367,464]{rect(x,y,42,58,0x18394a)}}
        for (i,c) in [0x10243d,0x32e6cf,0x10243d,0x23a9bd].enumerated(){
            let y=340-i*56
            poly([(0,40),(0,y),(281,y+20),(574,y-33),(833,y+23),(1024,y),(1024,40)],c)
        }
        NSGraphicsContext.restoreGraphicsState()
        let suffix=scale==1 ? "" : "@2x"
        try image.representation(using:.png,properties:[:])!.write(to:path.appendingPathComponent("icon_\(base)x\(base)\(suffix).png"))
    }
}
