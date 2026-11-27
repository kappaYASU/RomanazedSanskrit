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
        
        VStack(alignment: .leading, spacing: 12) {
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
            
            Text("Input: Romanized Sanskrit Text")
            TextEditor(text: $inputText)
                .font(.system(size: textFontSize))
                .lineSpacing(3)
                .border(Color.gray)
                .frame(maxWidth: .infinity)
                .frame(minHeight: 120)
                .layoutPriority(1)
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
            
                
                /* ForEach(0..<selectNames.count, id: \.self, content: { index in
                 HStack {
                 Image(systemName: selectedIndex == index ? "checkmark.circle.fill" : "circle")
                 .foregroundColor(.blue)
                 Text(layoutNames[index])
                 }
                 .frame(height: 40)
                 .onTapGesture {
                 selectedIndex = index
                 selected_script = Int32(selectNames[index])
                 }
                 })*/
                
            Text("Output: \(layoutNames[selectedScript]) Text")

            TextEditor(text: $outputText)
                .font(.system(size: DevtextFontSize))
                .lineSpacing(8)
                .padding()
                .border(Color.blue)
                .frame(maxWidth: .infinity)
                .frame(minHeight: 120)
                .layoutPriority(1)
        }
        .padding()
        .frame(minWidth: 600, minHeight: 500)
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
