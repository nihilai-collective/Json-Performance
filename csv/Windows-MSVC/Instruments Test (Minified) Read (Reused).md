
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2869.62 | 0.0812124 | 3852.94ms | 108313 | 2560 | 2.18775e+06 | 35996.2 | 0.0267969 | 1.05843 | 1(Win) | true |
| Glaze | 1753.52 | 0.0716006 | 6154.35ms | 108313 | 1280 | 2.27711e+06 | 58907.4 | 0.031952 | 1.73255 | 2(Loss) | true |
| Jsonifier (two-stage) | 1700.76 | 0.0339736 | 6341.28ms | 108313 | 4890 | 2.08194e+06 | 60734.9 | 0.00996029 | 1.78635 | 3(Loss) | true |
| simdjson (ondemand) | 1040.27 | 0.136867 | 5241.77ms | 108313 | 80 | 1.47758e+06 | 99296.2 | 0.0541017 | 2.92097 | 4(Loss) | true |
