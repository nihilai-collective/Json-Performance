
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2238.25 | 0.0376146 | 7791.87ms | 631514 | 1280 | 1.31121e+07 | 269076 | 0.133728 | 1.35779 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1970.86 | 0.0565535 | 8751.77ms | 631514 | 1280 | 3.82281e+07 | 305581 | 0.00120162 | 1.54201 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1969.16 | 0.0442972 | 8736.26ms | 631514 | 1280 | 2.34946e+07 | 305846 | 0.149835 | 1.54339 | 2(Tie) | true |
| simdjson (ondemand) | 1635.87 | 0.1274 | 5055.47ms | 631514 | 640 | 1.40796e+08 | 368159 | 0.0678594 | 1.85772 | 4(Loss) | true |
