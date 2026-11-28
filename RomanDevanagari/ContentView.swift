import SwiftUI
#if os(macOS)
import AppKit
#elseif os(iOS)
import UIKit
#endif

struct ContentView: View {
    @State private var inputText = ""
    @State private var outputText = ""
    // 文字サイズ
    @State private var textFontSize: CGFloat = 18
    @State private var DevtextFontSize: CGFloat = 18
    @State private var selectedIndex = 0
    private let layoutNames = ["Devanagari","Bengali","Malayalam","Telugu","Kannada","Simhala","Oliya","Grantha","Siddham"]
    @State private var selectNames = [0,1,2,3,4,5,6,7,8]
    @State private var selectedScript: Int = 0

    var body: some View {
        #if os(iOS)
        GeometryReader { geometry in
            let width = geometry.size.width
            let height = geometry.size.height
            
            let isLandscape = width > height
            
            let editorMinHeight: CGFloat = {
                if width < 600 {
                    // iPhone相当
                    return isLandscape ? 80 : 100
                } else {
                    // iPad相当
                    return isLandscape ? 180 : 140
                }
            }}
        #endif
        
        VStack(alignment: .leading, spacing: 12) {
            #if os(macOS)
            HStack {
                Text("Font Size in Input Text")

                Slider(
                    value: $textFontSize,
                    in: 10...60,
                    step: 1
                )

                Text("\(Int(textFontSize)) pt")
                    .frame(width: 55)
            }
            .padding(.horizontal)
            .padding(.vertical, 8)

            Divider()
            #endif
            
            Text("Input: Romanized Sanskrit Text")
            /*TextEditor(text: $inputText)
                .font(.system(size: textFontSize))
                .lineSpacing(3)
                .border(Color.gray)
                .frame(maxWidth: .infinity)
                .frame(minHeight: 120)
                .layoutPriority(1)*/
#if os(macOS)
            PinchTextEditor(text: $inputText,
                            fontSize: $textFontSize,
                            lineSpacing: 3,
                            minHeight: 100
                            )
#elseif os(iOS)
            PinchTextEditor(text: $inputText,
                            fontSize: $textFontSize,
                            lineSpacing: 3,
                            minHeight: editorMinHeight
                            )
#endif
            HStack {
                Button("To Indic Script") {
                    selected_script = Int32(selectedScript)
                    let result = callCFunction(with: inputText)
                    outputText = result
#if os(macOS)
                    let pasteboard = NSPasteboard.general
                    pasteboard.clearContents()
                    pasteboard.setString(result, forType: .string)
#elseif os (iOS)
                    UIPasteboard.general.string = result
#endif
                }
                Picker("", selection: $selectedScript) {
                    ForEach(selectNames.indices, id: \.self) { index in
                        Text(layoutNames[index])
                            .tag(selectNames[index])
                    }
                   
                }
                .pickerStyle(.menu)
                Spacer()

                
            }
            Text("Output: \(layoutNames[selectedScript]) Text")

            /*TextEditor(text: $outputText)
                .font(.system(size: DevtextFontSize))
                .lineSpacing(8)
                .padding()
                .border(Color.blue)
                .frame(maxWidth: .infinity)
                .frame(minHeight: 120)
                .layoutPriority(1)*/
#if os(macOS)
            PinchTextEditor(text: $outputText,
                            fontSize: $DevtextFontSize,
                            lineSpacing: 8,
                            minHeight: 100,
                            )
#elseif os(iOS)
            PinchTextEditor(text: $outputText,
                            fontSize: $DevtextFontSize,
                            lineSpacing: 8,
                            minHeight: editorMinHeight
                            )
#endif
        }
        .padding()
        #if os(macOS)
        .frame(minWidth: 600, minHeight: 500)
        #elseif os(iOS)
        .frame(
            maxWidth: .infinity,
            maxHeight: .infinity
        )
        #endif
        #if os(macOS)
        Divider()
        HStack {
            Text("Font Size in Output Text")

            Slider(
                value: $DevtextFontSize,
                in: 10...60,
                step: 1
            )

            Text("\(Int(DevtextFontSize)) pt")
                .frame(width: 55)
        }
        .padding(.horizontal)
        .padding(.vertical, 8)
        #endif


    }

    func callCFunction(with text: String) -> String {
        return text.withCString { cString in
            guard let resultPtr = convert_text(cString) else {
                return "C function returns NULL"
            }

           let result = String(cString: resultPtr)
            free_text(resultPtr)

            return result
        }
    }
}

struct PinchTextEditor: View {
    @Binding var text: String
    @Binding var fontSize: CGFloat

    // TextEditorの表示設定
    var lineSpacing: CGFloat = 3
    var minHeight: CGFloat = 100
    var borderColor: Color = .gray
    var layoutPriorityValue: Double = 1

    @GestureState private var magnification: CGFloat = 1.0

    private var currentFontSize: CGFloat {
        min(
            max(fontSize * magnification, 12),
            60
        )
    }

    var body: some View {
        TextEditor(text: $text)
            .font(.system(size: currentFontSize))
            .lineSpacing(lineSpacing)
            .border(borderColor)
            .frame(
                maxWidth: .infinity,
                minHeight: minHeight
            )
            .layoutPriority(layoutPriorityValue)
            .gesture(
                MagnifyGesture()
                    .updating($magnification) { value, state, _ in
                        state = value.magnification
                    }
                    .onEnded { value in
                        fontSize *= value.magnification
                        fontSize = min(
                            max(fontSize, 12),
                            60
                        )
                    }
            )
    }
}
