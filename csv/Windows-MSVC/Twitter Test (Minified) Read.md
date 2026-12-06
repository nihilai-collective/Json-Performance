
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1247.69 | 0.330768 | 9584.76ms | 466906 | 40 | 5.57381e+07 | 356880 | 1.08101 | 1.98408 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 979.646 | 0.566703 | 5734.33ms | 466906 | 640 | 4.24632e+09 | 454528 | 1.16531 | 2.52695 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 964.404 | 0.704183 | 5797.5ms | 466906 | 320 | 3.38269e+09 | 461712 | 0.773255 | 2.56686 | 2(Tie) | true |
| simdjson (ondemand) | 872.355 | 0.370526 | 6577.46ms | 466906 | 40 | 1.43077e+08 | 510430 | 0.54944 | 2.83771 | 4(Loss) | true |
