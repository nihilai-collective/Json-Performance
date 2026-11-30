
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 698.211 | 0.375256 | 9597.49ms | 2251027 | 160 | 2.12992e+10 | 3.07464e+06 | 0.473716 | 4.35289 | 1(Win) | true |
| Jsonifier (two-stage) | 644.531 | 0.487317 | 5013.09ms | 2251027 | 80 | 2.1076e+10 | 3.33071e+06 | 0.608123 | 4.71536 | 2(Loss) | true |
| simdjson (ondemand) | 435.716 | 0.38243 | 7405.9ms | 2251027 | 30 | 1.06507e+10 | 4.92694e+06 | 0.0275433 | 6.97542 | 3(Loss) | true |
| Glaze | 410.134 | 0.419609 | 7901.83ms | 2251027 | 40 | 1.92956e+10 | 5.23426e+06 | 0.21095 | 7.41064 | 4(Loss) | true |
