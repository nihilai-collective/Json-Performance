
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1868.75 | 0.548526 | 3985.04ms | 83958 | 640 | 3.53504e+07 | 42846 | 0.597234 | 1(Win) | true |
| Jsonifier (two-stage) | 1600.1 | 1.82019 | 4565.33ms | 83958 | 4890 | 4.0567e+09 | 50039.8 | 0.359065 | 2(Loss) | true |
| Glaze | 1398.14 | 0.223447 | 5536.31ms | 83958 | 4890 | 8.00717e+07 | 57267.8 | 0.0108164 | 3(Loss) | true |
| simdjson (ondemand) | 860.461 | 0.781221 | 8838.34ms | 83958 | 320 | 1.69106e+08 | 93053.2 | 3.12319 | 4(Loss) | true |
