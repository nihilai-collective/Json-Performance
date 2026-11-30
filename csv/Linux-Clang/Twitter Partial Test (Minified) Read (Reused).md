
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8438.42 | 0.0481027 | 6160.86ms | 466906 | 4890 | 3.15053e+06 | 52767.7 | 0.00248028 | 0.59483 | 3.00306 | 0.407714 | 0.000957639 | 9.3414e-06 | 5.66011e-06 | 1(Win) | true |
| Jsonifier | 8331.65 | 0.0693299 | 6193.93ms | 466906 | 2560 | 3.51462e+06 | 53443.9 | 0.157917 | 0.595742 | 3.00409 | 0.407932 | 0.000961443 | 1.36855e-05 | 8.84479e-06 | 2(Loss) | true |
| simdjson (ondemand) | 7046.57 | 0.0700793 | 7134.65ms | 466906 | 1280 | 2.51011e+06 | 63190.5 | 0.193396 | 0.714296 | 3.4401 | 0.371267 | 0.000792242 | 9.67473e-06 | 3.12563e-06 | 3(Loss) | true |
| Glaze | 3441.27 | 0.080177 | 7040.85ms | 466906 | 640 | 6.88813e+06 | 129393 | 0.022866 | 1.46075 | 5.69562 | 0.986105 | 0.00166025 | 1.95435e-05 | 1.52734e-05 | 4(Loss) | true |
