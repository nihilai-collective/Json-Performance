
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 656.402 | 0.0951345 | 8429.09ms | 1834197 | 160 | 1.02837e+09 | 2.66487e+06 | 0.114488 | 1(Win) | true |
| Jsonifier (two-stage) | 615.844 | 0.152117 | 8894.85ms | 1834197 | 160 | 2.98694e+09 | 2.84037e+06 | 0.0806382 | 2(Loss) | true |
| Glaze | 487.543 | 0.100658 | 5485.45ms | 1834197 | 40 | 5.21704e+08 | 3.58784e+06 | 0.244036 | 3(Loss) | true |
| simdjson (ondemand) | 427.642 | 0.0791601 | 6295.68ms | 1834197 | 30 | 3.14532e+08 | 4.0904e+06 | 0.0494133 | 4(Loss) | true |
