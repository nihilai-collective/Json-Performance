
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 10334.6 | 0.195808 | 5905.74ms | 631514 | 1280 | 1.66668e+07 | 58276.2 | 0.229348 | 0.239423 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 10326.4 | 0.360042 | 5842.28ms | 631514 | 1280 | 5.644e+07 | 58322.4 | 0.0345921 | 0.239602 | 1(Tie) | true |
| simdjson (ondemand) | 8652.65 | 0.160857 | 7102.58ms | 631514 | 640 | 8.02288e+06 | 69603.9 | 0.0548205 | 0.285942 | 3(Loss) | true |
| Glaze | 3856.57 | 0.47347 | 7816.94ms | 631514 | 80 | 4.37359e+07 | 156164 | 0.0711245 | 0.641849 | 4(Loss) | true |
