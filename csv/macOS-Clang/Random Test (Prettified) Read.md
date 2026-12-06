
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1710.27 | 0.0723721 | 5435.96ms | 728486 | 320 | 2.76571e+07 | 406216 | 0.0713297 | 1(Win) | true |
| Jsonifier (two-stage) | 1450.46 | 0.18982 | 6143.26ms | 728486 | 30 | 2.4799e+07 | 478978 | 0.0115816 | 2(Loss) | true |
| Glaze | 1205.6 | 0.0479534 | 7484.01ms | 728486 | 640 | 4.88713e+07 | 576259 | 0.138645 | 3(Loss) | true |
| simdjson (ondemand) | 987.893 | 0.142641 | 9053.55ms | 728486 | 30 | 3.01881e+07 | 703253 | 0.0596443 | 4(Loss) | true |
