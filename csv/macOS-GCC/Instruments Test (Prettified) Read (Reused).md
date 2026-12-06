
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3255.96 | 0.168941 | 5829.53ms | 183677 | 640 | 5.28688e+06 | 53799.2 | 0.337198 | 1(Win) | true |
| Jsonifier (two-stage) | 2509.4 | 0.202562 | 7208.15ms | 183677 | 2560 | 5.11829e+07 | 69804.8 | 1.06795 | 2(Loss) | true |
| Glaze | 2273.79 | 0.0542613 | 8018.84ms | 183677 | 4890 | 8.54471e+06 | 77037.8 | 0.090143 | 3(Loss) | true |
| simdjson (reflection) | 1991.64 | 0.254747 | 9045.49ms | 183677 | 640 | 3.21282e+07 | 87951.6 | 0.829432 | 4(Loss) | true |
| simdjson (ondemand) | 1647.08 | 0.203732 | 5317.27ms | 183677 | 2560 | 1.20181e+08 | 106350 | 0.374893 | 5(Loss) | true |
