
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1398.02 | 0.194075 | 7677.55ms | 728486 | 80 | 7.44126e+07 | 496945 | 0.852424 | 1.77082 | 1(Win) | true |
| Jsonifier (two-stage) | 1309.65 | 0.334869 | 8335.53ms | 728486 | 30 | 9.46681e+07 | 530477 | 2.40757 | 1.89026 | 2(Loss) | true |
| Glaze | 1007.42 | 0.107768 | 5046.47ms | 728486 | 320 | 1.76746e+08 | 689621 | 0.464035 | 2.45741 | 3(Loss) | true |
| simdjson (ondemand) | 835.644 | 0.146567 | 5951.67ms | 728486 | 160 | 2.37569e+08 | 831381 | 0.043245 | 2.9626 | 4(Loss) | true |
