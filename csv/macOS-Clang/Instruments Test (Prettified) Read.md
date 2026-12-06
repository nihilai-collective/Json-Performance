
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2961.97 | 0.129488 | 6084.14ms | 183677 | 640 | 3.75306e+06 | 59139.1 | 0.0329866 | 1(Win) | true |
| Jsonifier (two-stage) | 2510.17 | 0.226664 | 7167.24ms | 183677 | 160 | 4.00304e+06 | 69783.3 | 0.123748 | 2(Loss) | true |
| Glaze | 1951.9 | 0.0392281 | 9113.69ms | 183677 | 4890 | 6.06033e+06 | 89742.3 | 0.0238298 | 3(Loss) | true |
| simdjson (ondemand) | 1130.53 | 0.0740505 | 7976.1ms | 183677 | 640 | 8.42522e+06 | 154943 | 0.0190346 | 4(Loss) | true |
