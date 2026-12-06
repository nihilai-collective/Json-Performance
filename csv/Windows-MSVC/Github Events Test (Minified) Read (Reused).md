
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1568.23 | 0.137239 | 4080.02ms | 53331 | 4890 | 9.68725e+06 | 32431.7 | 0.140686 | 1.57708 | 1(Win) | true |
| Jsonifier (two-stage) | 1338.26 | 0.385342 | 4540.27ms | 53331 | 320 | 6.86317e+06 | 38005 | 0.085442 | 1.84838 | 2(Loss) | true |
| Glaze | 1196.87 | 0.132158 | 5161.74ms | 53331 | 2560 | 8.07407e+06 | 42494.6 | 0.560084 | 2.06698 | 3(Loss) | true |
| simdjson (ondemand) | 771.387 | 0.200314 | 7431.02ms | 53331 | 640 | 1.11639e+07 | 65933.8 | 0.34767 | 3.20811 | 4(Loss) | true |
