
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 10425.2 | 0.626436 | 5949.56ms | 631514 | 40 | 5.23851e+06 | 57769.3 | 0.0527827 | 0.237311 | 1(Win) | true |
| Jsonifier | 9894.7 | 0.158609 | 5931.73ms | 631514 | 1280 | 1.19296e+07 | 60866.8 | 0.00130663 | 0.25003 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 8844.67 | 0.212998 | 6849.54ms | 631514 | 320 | 6.73137e+06 | 68092.9 | 0.205184 | 0.279782 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 8833 | 0.0957165 | 6750.45ms | 631514 | 2560 | 1.09034e+07 | 68182.8 | 0.729642 | 0.280134 | 3(Tie) | true |
| Glaze | 3905.54 | 0.122612 | 8176.12ms | 631514 | 640 | 2.28799e+07 | 154206 | 1.4517 | 0.633807 | 5(Loss) | true |
