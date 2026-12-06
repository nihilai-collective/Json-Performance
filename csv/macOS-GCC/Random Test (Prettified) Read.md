
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1429.59 | 0.216306 | 6255.59ms | 728486 | 640 | 7.07197e+08 | 485972 | 0.412227 | 1(Win) | true |
| Jsonifier (two-stage) | 1372.21 | 0.176913 | 6464.77ms | 728486 | 30 | 2.40682e+07 | 506291 | 0.139698 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1080.13 | 0.180454 | 8491.85ms | 728486 | 40 | 5.38874e+07 | 643200 | 0.0318509 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1069.22 | 1.06119 | 8702.42ms | 728486 | 80 | 3.80346e+09 | 649760 | 1.27101 | 3(Tie) | true |
| simdjson (reflection) | 989.234 | 0.244844 | 8552.83ms | 728486 | 640 | 1.89235e+09 | 702299 | 0.507648 | 5(Loss) | true |
