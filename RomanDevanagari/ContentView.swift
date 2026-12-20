import SwiftUI
#if os(macOS)
import AppKit
#elseif os(iOS) || os(visionOS)
import UIKit
#endif

struct ContentView: View {
    @State private var inputText = ""
    @State private var outputText = ""
    // 文字サイズ
    @State private var textFontSize: CGFloat = 18
    @State private var DevtextFontSize: CGFloat = 18
    @State private var selectedIndex = 0
    private let layoutNames = ["Devanagari","Bengali","Malayalam","Telugu","Kannada","Sinhala","Oriya","Grantha","Siddham","Gurmukhi","Nandinagari","Sharada"]
    @State private var selectNames = [0,1,2,3,4,5,6,7,8,9,10,11]
    @State private var selectedScript: Int = 0
    @State private var autoCopyResult = false
    @State private var IndicScript: Int = 0
    @State private var editorMinHeight: CGFloat = 120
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
    func callCReverseFunction(with text: String) -> String {
        return text.withCString {cIndic in
            guard let resultPtr = romanize(cIndic) else {
                return "C function returns NULL"
            }
            let result = String(cString: resultPtr)
            free_text(resultPtr)
            
            return result
        }
    }
    func identifyIndic(_ text: String) -> Int {
        let sample = text.prefix(100)
        // 空文字列の場合はC関数を呼ばない
        guard !sample.isEmpty else {
            return -1
        }// UTF-8のバイト列に、C文字列の終端を追加する
        let bytes = Array(text.utf8) + [0]

        return bytes.withUnsafeBufferPointer { buffer in
            Int(identify_indic(buffer.baseAddress!))
        }
    }
#if os(macOS)
    private var macOSContent: some View {
        VStack(alignment: .leading, spacing: 12) {
            
            HStack {
                Text("Font Size in Romanized Text")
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
            Text("Romanized Sanskrit Text")
                .padding(.leading, 10)
            PinchTextEditor(text: $inputText,
                            fontSize: $textFontSize,
                            lineSpacing: 3,
                            minHeight: 80
            )
            .padding()
            .frame(minWidth: 300, minHeight: 150)
            HStack {
                Button("To Indic Script") {
                    selected_script = Int32(selectedScript)
                    let result = callCFunction(with: inputText)
                    outputText = result
                    if(autoCopyResult){
                        let pasteboard = NSPasteboard.general
                        pasteboard.clearContents()
                        pasteboard.setString(result, forType: .string)
                    }
                }
                .keyboardShortcut(.return, modifiers: .control)
                Picker("", selection: $selectedScript) {
                    ForEach(selectNames.indices, id: \.self) { index in
                        Text(layoutNames[index])
                            .tag(selectNames[index])
                    }
                    
                }
                .pickerStyle(.menu)
                Text("You can also use the following key: Control(^)+Return")
                Spacer()
                let index = identifyIndic(outputText)
                if layoutNames.indices.contains(index){
                    Text("From \(layoutNames[index])")}
                    else{
                    Text("From Unidentified")
                    }
                Button("To Roman"){
                    let result = callCReverseFunction(with: outputText)
                    inputText = result
                }
                .padding()
            }
            .padding(.leading, 10)
            HStack{
                Text("Indic: \(layoutNames[selectedScript]) Text")
                Toggle(
                    "Copy to Clipboard",
                    isOn: $autoCopyResult
                )
                .toggleStyle(.checkbox)
            }
                .padding(.leading, 10)
            PinchTextEditor(text: $outputText,
                            fontSize: $DevtextFontSize,
                            lineSpacing: 8,
                            minHeight: 100,
            )
            .padding()
            .frame(minWidth: 300, minHeight: 200)
            Divider()
            HStack {
                Text("Font Size in Indic Script Text")
                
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
    }
#elseif os(iOS) || os(visionOS)
    private var iOSContent: some View {
        GeometryReader { geometry in
            VStack {
                Text("Romanized Sanskrit Text")
                    .padding(.leading, 10)
                PinchTextEditor(text: $inputText,
                                fontSize: $textFontSize,
                                lineSpacing: 3,
                                minHeight: editorMinHeight
                )
                HStack {
                    Button("To Indic Script") {
                        selected_script = Int32(selectedScript)
                        let result = callCFunction(with: inputText)
                        outputText = result
                        if(autoCopyResult){
                            UIPasteboard.general.string = result
                        }
                    }
                    Picker("", selection: $selectedScript) {
                        ForEach(selectNames.indices, id: \.self) { index in
                            Text(layoutNames[index])
                                .tag(selectNames[index])
                        }
                        
                    }
                    .pickerStyle(.menu)
                    
                    Toggle(
                        "Copy",
                        isOn: $autoCopyResult
                    )
                   // .toggleStyle(.checkbox)
                    
                    Spacer()
                    let index = identifyIndic(outputText)
                    if layoutNames.indices.contains(index){
                        Text("From \(layoutNames[index])")}
                        else{
                        Text("From Unidentified")
                        }
                    Button("To Roman"){
                        let result = callCReverseFunction(with: outputText)
                        inputText = result
                    }
                    .padding()
                    
                }
                .padding(.leading, 10)
                PinchTextEditor(text: $outputText,
                                fontSize: $DevtextFontSize,
                                lineSpacing: 8,
                                minHeight: editorMinHeight
                )
                
            }
            .onAppear {
                updateEditorMinHeight(
                    width: geometry.size.width,
                    isLandscape: geometry.size.width > geometry.size.height
                )
            }
            .onChange(of: geometry.size) { _, newSize in
                updateEditorMinHeight(
                    width: newSize.width,
                    isLandscape: newSize.width > newSize.height
                )
            }
            .frame(
                maxWidth: .infinity,
                maxHeight: .infinity
            )
        }
    }
    private func updateEditorMinHeight(
        width: CGFloat,
        isLandscape: Bool
    ) {
        if width < 600 {
            editorMinHeight = isLandscape ? 80 : 100
        } else {
            editorMinHeight = isLandscape ? 180 : 140
        }
    }

#endif
    var body: some View {
#if os(macOS)
        macOSContent
#elseif os(iOS) || os(visionOS)
        iOSContent
#endif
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
