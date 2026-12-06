
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 712.669 | 0.053467 | 640.023ms | 4604 | 80 | 868.073 | 6160.95 | 0.0426252 | 1(Win) | true |
| Jsonifier (two-stage) | 593.781 | 0.0423869 | 768.819ms | 4604 | 160 | 1571.81 | 7394.5 | 0.0402164 | 2(Loss) | true |
| Glaze | 386.352 | 0.0685757 | 1155.93ms | 4604 | 80 | 4858.88 | 11364.6 | 0.0104502 | 3(Loss) | true |
| simdjson (ondemand) | 331.296 | 0.0916926 | 1342.54ms | 4604 | 40 | 5907 | 13253.1 | 0.0237736 | 4(Loss) | true |
