
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1354 | 0.492626 | 7029.39ms | 728486 | 30 | 1.91673e+08 | 513101 | 0.438785 | 1(Win) | true |
| Jsonifier (two-stage) | 1306.97 | 0.302887 | 6783.57ms | 728486 | 640 | 1.65902e+09 | 531562 | 0.987452 | 2(Loss) | true |
| simdjson (reflection) | 1224.5 | 0.154131 | 7707.98ms | 728486 | 30 | 2.29418e+07 | 567364 | 0.556386 | 3(Loss) | true |
| Glaze | 1154.11 | 1.34073 | 8506.63ms | 728486 | 30 | 1.9541e+09 | 601967 | 0.769956 | 4(Loss) | true |
| simdjson (ondemand) | 1033.51 | 0.806542 | 8918.86ms | 728486 | 80 | 2.35156e+09 | 672211 | 3.17397 | 5(Loss) | true |
