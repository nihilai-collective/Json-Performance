
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1607.39 | 0.62777 | 486.707ms | 7932 | 640 | 558601 | 4706.09 | 0.530708 | 1.53035 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1601.99 | 0.385995 | 482.98ms | 7932 | 2560 | 850444 | 4721.95 | 0.140436 | 1.53501 | 1(Tie) | true |
| simdjson (ondemand) | 1227.34 | 0.279709 | 636.78ms | 7932 | 1280 | 380416 | 6163.36 | 0.307074 | 2.00795 | 3(Loss) | true |
| Glaze | 1117.36 | 0.175632 | 680.341ms | 7932 | 30 | 4241.38 | 6770 | 0.19656 | 2.20425 | 4(Loss) | true |
