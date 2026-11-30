
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2104.43 | 0.115057 | 238.899ms | 5094 | 30 | 211.637 | 2308.47 | 0.11565 | 1.16319 | 1(Win) | true |
| Jsonifier (two-stage) | 1601.1 | 0.56347 | 314.791ms | 5094 | 640 | 187070 | 3034.18 | 0.00144188 | 1.53199 | 2(Loss) | true |
| Glaze | 1212.76 | 0.184744 | 428.511ms | 5094 | 4890 | 267802 | 4005.75 | 0.605981 | 2.02756 | 3(Loss) | true |
| simdjson (ondemand) | 833.127 | 0.17548 | 584.191ms | 5094 | 2560 | 268033 | 5831.06 | 0.438484 | 2.95714 | 4(Loss) | true |
