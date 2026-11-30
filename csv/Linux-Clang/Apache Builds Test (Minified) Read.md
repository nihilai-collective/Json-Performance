
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1777.73 | 0.0481443 | 5837.71ms | 94653 | 2560 | 1.52991e+06 | 50777.2 | 0.0260535 | 2.82843 | 12.0317 | 2.47933 | 0.00930055 | 1.6747e-05 | 8.03923e-06 | 1(Win) | true |
| Glaze | 1473.42 | 0.0801013 | 6863.98ms | 94653 | 1280 | 3.0825e+06 | 61264.2 | 0.0526826 | 3.40984 | 15.8234 | 3.1118 | 0.0135992 | 2.00898e-05 | 1.03751e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1420.23 | 0.12373 | 7173.03ms | 94653 | 160 | 989521 | 63559 | 0.124557 | 3.55961 | 16.2567 | 2.91317 | 0.0127475 | 1.11592e-05 | 3.03741e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1212.86 | 0.0377068 | 8210.48ms | 94653 | 4890 | 3.85121e+06 | 74425.9 | 0.100359 | 4.13933 | 16.9216 | 3.13305 | 0.0111484 | 3.41707e-05 | 1.79128e-05 | 4(Loss) | true |
