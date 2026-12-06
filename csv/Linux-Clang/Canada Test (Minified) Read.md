
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 797.887 | 0.179666 | 8469.67ms | 2251027 | 80 | 1.8694e+09 | 2.69054e+06 | 0.0817702 | 3.10284 | 1(Win) | true |
| Glaze | 722.817 | 0.469502 | 9340.86ms | 2251027 | 160 | 3.111e+10 | 2.96997e+06 | 0.139849 | 3.42516 | 2(Loss) | true |
| Jsonifier (two-stage) | 709.996 | 0.520622 | 9288.14ms | 2251027 | 40 | 9.91185e+09 | 3.0236e+06 | 0.120489 | 3.48664 | 3(Loss) | true |
| simdjson (ondemand) | 648.167 | 0.430954 | 5085.19ms | 2251027 | 30 | 6.11184e+09 | 3.31203e+06 | 0.877496 | 3.81955 | 4(Loss) | true |
