
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1930.99 | 0.260667 | 6109.33ms | 728486 | 640 | 5.629e+08 | 359783 | 0.0601836 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 1502.03 | 1.10527 | 6929.6ms | 728486 | 30 | 7.84049e+08 | 462532 | 0.837163 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1497.67 | 0.552167 | 8071.18ms | 728486 | 30 | 1.96823e+08 | 463881 | 1.2767 | 2(Tie) | true |
| simdjson (reflection) | 1412.2 | 0.368785 | 8028.25ms | 728486 | 640 | 2.10656e+09 | 491953 | 1.17357 | 4(Loss) | true |
| simdjson (ondemand) | 1302.42 | 0.214409 | 8829.02ms | 728486 | 160 | 2.09289e+08 | 533421 | 1.05067 | 5(Loss) | true |
