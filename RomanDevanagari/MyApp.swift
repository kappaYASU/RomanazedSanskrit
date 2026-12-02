import SwiftUI

@main struct MyApp: App {
    init() {
        script_num = 0;
        guard let defPath = Bundle.main.path(forResource: "define_dev_list",
                                             ofType: "tbl") else {
            print("define_dev_list.tbl is not found")
            return
        }

        let ok = defPath.withCString { path in
            prepare(path)
        }

        if ok != 0 {
            print("Preparing devanagari is failed")
        }
        else{
            print("Preparing devanagari is succeeded")
        }
        script_num = 1;
        guard let defPath = Bundle.main.path(forResource: "define_ben_list",
                                             ofType: "tbl") else {
            print("define_ben_list.tbl is not found")
            return
        }

        let ok1 = defPath.withCString { path in
            prepare(path)
        }

        if ok1 != 0 {
            print("Preparing bengali is failed")
        }
        else{
            print("Preparing bengali is succeeded")
        }
        script_num = 2;
        guard let defPath = Bundle.main.path(forResource: "define_mal_list",
                                             ofType: "tbl") else {
            print("define_mal_list.tbl is not found")
            return
        }

        let ok2 = defPath.withCString { path in
            prepare(path)
        }

        if ok2 != 0 {
            print("Preparing malathi is failed")
        }
        else{
            print("Preparing malathi is succeeded")
        }
        script_num = 3;
        guard let defPath = Bundle.main.path(forResource: "define_tel_list",
                                             ofType: "tbl") else {
            print("define_tel_list.tbl is not found")
            return
        }

        let ok3 = defPath.withCString { path in
            prepare(path)
        }

        if ok3 != 0 {
            print("Preparing telugu is failed")
        }
        else{
            print("Preparing telugu is succeeded")
        }
        script_num = 4;
        guard let defPath = Bundle.main.path(forResource: "define_kan_list",
                                             ofType: "tbl") else {
            print("define_kan_list.tbl is not found")
            return
        }

        let ok4 = defPath.withCString { path in
            prepare(path)
        }

        if ok4 != 0 {
            print("Preparing kannada is failed")
        }
        else{
            print("Preparing kannada is succeeded")
        }
        script_num = 5;
        guard let defPath = Bundle.main.path(forResource: "define_sim_list",
                                             ofType: "tbl") else {
            print("define_sim_list.tbl is not found")
            return
        }

        let ok5 = defPath.withCString { path in
            prepare(path)
        }

        if ok5 != 0 {
            print("Preparing simhala is failed")
        }
        else{
            print("Preparing simhala is succeeded")
        }
        script_num = 6;
        guard let defPath = Bundle.main.path(forResource: "define_oli_list",
                                             ofType: "tbl") else {
            print("define_oli_list.tbl is not found")
            return
        }

        let ok6 = defPath.withCString { path in
            prepare(path)
        }

        if ok6 != 0 {
            print("Preparing oliya is failed")
        }
        else{
            print("Preparing oliya is succeeded")
        }
        script_num = 7;
        guard let defPath = Bundle.main.path(forResource: "define_gra_list",
                                             ofType: "tbl") else {
            print("define_gra_list.tbl is not found")
            return
        }

        let ok7 = defPath.withCString { path in
            prepare(path)
        }

        if ok7 != 0 {
            print("Preparing grantha is failed")
        }
        else{
            print("Preparing grantha is succeeded")
        }
        script_num = 8;
        guard let defPath = Bundle.main.path(forResource: "define_sid_list",
                                             ofType: "tbl") else {
            print("define_sid_list.tbl is not found")
            return
        }

        let ok8 = defPath.withCString { path in
            prepare(path)
        }

        if ok8 != 0 {
            print("Preparing siddham is failed")
        }
        else{
            print("Preparing siddham is succeeded")
        }
        script_num = 9;
        guard let defPath = Bundle.main.path(forResource: "define_gur_list",
                                             ofType: "tbl") else {
            print("define_gur_list.tbl is not found")
            return
        }

        let ok9 = defPath.withCString { path in
            prepare(path)
        }

        if ok9 != 0 {
            print("Preparing gurmukhi is failed")
        }
        else{
            print("Preparing gurmuki is succeeded")
        }
        script_num = 10;
        guard let defPath = Bundle.main.path(forResource: "define_nan_list",
                                             ofType: "tbl") else {
            print("define_nan_list.tbl is not found")
            return
        }

        let ok10 = defPath.withCString { path in
            prepare(path)
        }

        if ok10 != 0 {
            print("Preparing nandinagari is failed")
        }
        else{
            print("Preparing nandinagari is succeeded")
        }
        script_num = 11;
        guard let defPath = Bundle.main.path(forResource: "define_sha_list",
                                             ofType: "tbl") else {
            print("define_sha_list.tbl is not found")
            return
        }

        let ok11 = defPath.withCString { path in
            prepare(path)
        }

        if ok11 != 0 {
            print("Preparing sharada is failed")
        }
        else{
            print("Preparing sharada is succeeded")
        }
    }
    
    
    var body: some Scene {
        WindowGroup {
            ContentView()
        }
    }
}
