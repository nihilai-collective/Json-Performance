
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 911.258 | 0.346988 | 5072.43ms | 94653 | 1280 | 1.51226e+08 | 99058.8 | 0.170299 | 3.33446 | 1(Win) | true |
| Glaze | 869.505 | 0.291556 | 5309.33ms | 94653 | 2560 | 2.34535e+08 | 103816 | 0.0142962 | 3.49473 | 2(Loss) | true |
| Jsonifier (two-stage) | 825.622 | 0.408586 | 5593.59ms | 94653 | 640 | 1.27718e+08 | 109333 | 0.0639834 | 3.68024 | 3(Loss) | true |
| simdjson (ondemand) | 754.536 | 0.26271 | 6132.76ms | 94653 | 1280 | 1.26437e+08 | 119634 | 0.0394929 | 4.02731 | 4(Loss) | true |
