
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1868.89 | 0.354098 | 3673.97ms | 65103 | 80 | 1.10706e+06 | 33221.3 | 0.908846 | 1(Win) | true |
| Glaze | 1605.72 | 0.396244 | 4281.52ms | 65103 | 160 | 3.75586e+06 | 38666.2 | 0.690329 | 2(Loss) | true |
| Jsonifier (two-stage) | 1585.89 | 0.272473 | 3913.56ms | 65103 | 4890 | 5.56429e+07 | 39149.6 | 0.669216 | 3(Loss) | true |
| simdjson (ondemand) | 865.79 | 0.41401 | 7076.2ms | 65103 | 1280 | 1.12826e+08 | 71711.5 | 0.934434 | 4(Loss) | true |
