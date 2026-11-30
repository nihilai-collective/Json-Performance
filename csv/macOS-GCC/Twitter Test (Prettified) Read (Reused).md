
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3089.09 | 0.294159 | 6316.17ms | 631514 | 160 | 5.26246e+07 | 194963 | 0.110091 | 1(Win) | true |
| Jsonifier (two-stage) | 2609.69 | 0.663903 | 7096.7ms | 631514 | 40 | 9.38979e+07 | 230778 | 1.52478 | 2(Loss) | true |
| Glaze | 2444.17 | 0.22462 | 7995.26ms | 631514 | 40 | 1.22535e+07 | 246406 | 2.2718 | 3(Loss) | true |
| simdjson (reflection) | 1635.83 | 1.02721 | 5152.64ms | 631514 | 40 | 5.72091e+08 | 368166 | 1.42906 | 4(Loss) | true |
| simdjson (ondemand) | 1374.78 | 1.07658 | 5684.89ms | 631514 | 30 | 6.67282e+08 | 438076 | 0.293272 | 5(Loss) | true |
