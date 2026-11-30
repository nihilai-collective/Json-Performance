
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2714.61 | 0.232494 | 6630.75ms | 183677 | 2560 | 5.7618e+07 | 64528 | 0.287158 | 1(Win) | true |
| Jsonifier (two-stage) | 2522.1 | 0.216119 | 7347.6ms | 183677 | 1280 | 2.88392e+07 | 69453.3 | 0.42244 | 2(Loss) | true |
| Glaze | 1916.41 | 0.286344 | 9751.63ms | 183677 | 320 | 2.1921e+07 | 91404.4 | 0.115534 | 3(Loss) | true |
| simdjson (ondemand) | 981.322 | 0.929163 | 9131.22ms | 183677 | 80 | 2.2007e+08 | 178502 | 0.598047 | 4(Loss) | true |
