
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5742.6 | 0.312007 | 778.349ms | 2889 | 1280 | 2868.25 | 479.777 | 0.0690903 | 0.954184 | 3.75216 | 0.539633 | 0.000352901 | 4.05633e-05 | 1.62253e-06 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5719.38 | 0.18037 | 780.062ms | 2889 | 4890 | 3691.78 | 481.725 | 0.00196052 | 0.955835 | 3.75216 | 0.539633 | 0.000350883 | 4.40285e-05 | 7.14932e-06 | 1(Tie) | true |
| simdjson (ondemand) | 5546.59 | 0.389055 | 781.243ms | 2889 | 320 | 1195.13 | 496.731 | 0.113369 | 0.989154 | 3.79716 | 0.435445 | 0.00071716 | 5.73295e-05 | 3.24507e-06 | 3(Loss) | true |
| Glaze | 3035.09 | 0.160954 | 823.547ms | 2889 | 640 | 1366.26 | 907.77 | 0.0435287 | 1.74031 | 6.80547 | 1.23364 | 0.000356957 | 2.32563e-05 | 1.62253e-06 | 4(Loss) | true |
