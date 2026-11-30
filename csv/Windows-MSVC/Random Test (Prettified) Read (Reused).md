
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1469.26 | 0.359676 | 7571.34ms | 728486 | 40 | 1.15699e+08 | 472850 | 0.62351 | 1.68489 | 1(Win) | true |
| Jsonifier (two-stage) | 1231.2 | 0.258456 | 8394.27ms | 728486 | 80 | 1.70158e+08 | 564279 | 0.021049 | 2.01075 | 2(Loss) | true |
| Glaze | 1023.42 | 0.35748 | 9854.02ms | 728486 | 30 | 1.76667e+08 | 678837 | 0.173036 | 2.41903 | 3(Loss) | true |
| simdjson (ondemand) | 829.248 | 0.278021 | 5956.43ms | 728486 | 30 | 1.62761e+08 | 837793 | 0.31651 | 2.98553 | 4(Loss) | true |
