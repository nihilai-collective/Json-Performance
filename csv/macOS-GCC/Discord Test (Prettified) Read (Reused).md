
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2532.15 | 0.464321 | 3907.55ms | 83958 | 160 | 3.44907e+06 | 31620.8 | 0.370747 | 1(Win) | true |
| Jsonifier (two-stage) | 2004.24 | 0.183607 | 4489.45ms | 83958 | 4890 | 2.63094e+07 | 39949.6 | 0.528087 | 2(Loss) | true |
| Glaze | 1791.85 | 0.854802 | 4727.1ms | 83958 | 80 | 1.16719e+07 | 44684.8 | 0.301681 | 3(Loss) | true |
| simdjson (reflection) | 1621.16 | 0.507157 | 5515.31ms | 83958 | 320 | 2.00773e+07 | 49389.6 | 0.163865 | 4(Loss) | true |
| simdjson (ondemand) | 1549.38 | 1.37999 | 5821.68ms | 83958 | 30 | 1.52574e+07 | 51677.9 | 1.73617 | 5(Loss) | true |
