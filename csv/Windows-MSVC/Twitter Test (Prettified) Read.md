
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1581.55 | 0.241145 | 9733.2ms | 631514 | 1280 | 1.07937e+09 | 380804 | 0.12544 | 1.92144 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1443.43 | 0.167863 | 5300.56ms | 631514 | 80 | 3.92445e+07 | 417242 | 0.267344 | 2.10548 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1434.05 | 0.440944 | 5351.14ms | 631514 | 320 | 1.09737e+09 | 419969 | 0.259463 | 2.11908 | 2(Tie) | true |
| simdjson (ondemand) | 1246.39 | 0.2939 | 6142.76ms | 631514 | 640 | 1.29074e+09 | 483203 | 0.114375 | 2.43815 | 4(Loss) | true |
