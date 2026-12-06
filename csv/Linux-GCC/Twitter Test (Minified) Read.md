
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1883.98 | 0.0990301 | 5868.04ms | 466906 | 320 | 1.75304e+07 | 236349 | 0.194873 | 1.31395 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 1658.4 | 0.46809 | 6967.66ms | 466906 | 30 | 4.7387e+07 | 268497 | 0.277949 | 1.49268 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1650.33 | 0.092829 | 6738.47ms | 466906 | 320 | 2.00739e+07 | 269810 | 0.157579 | 1.49986 | 2(Tie) | true |
| Glaze | 1558.25 | 0.14169 | 7400.08ms | 466906 | 80 | 1.31146e+07 | 285754 | 0.134048 | 1.58863 | 4(Loss) | true |
| simdjson (ondemand) | 972.067 | 0.0845287 | 5825.03ms | 466906 | 320 | 4.7976e+07 | 458071 | 0.0982076 | 2.54675 | 5(Loss) | true |
