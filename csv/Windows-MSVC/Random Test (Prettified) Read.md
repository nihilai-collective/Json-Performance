
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1062.49 | 0.2335 | 8546.41ms | 728486 | 40 | 9.32463e+07 | 653880 | 0.399086 | 2.33002 | 1(Win) | true |
| Jsonifier (two-stage) | 1025.93 | 0.474714 | 8780.08ms | 728486 | 160 | 1.65344e+09 | 677178 | 1.92297 | 2.41305 | 2(Loss) | true |
| Glaze | 833.716 | 0.285867 | 5361.12ms | 728486 | 160 | 9.07938e+08 | 833304 | 0.175664 | 2.96943 | 3(Loss) | true |
| simdjson (ondemand) | 700.23 | 0.127326 | 6430.79ms | 728486 | 160 | 2.55336e+08 | 992157 | 1.59053 | 3.53553 | 4(Loss) | true |
