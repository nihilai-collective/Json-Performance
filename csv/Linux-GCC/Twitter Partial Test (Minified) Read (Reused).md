
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8588.59 | 0.0369114 | 6106.95ms | 466906 | 2560 | 937509 | 51845.1 | 0.0846421 | 0.588217 | 3.02326 | 0.397061 | 0.000979457 | 1.34094e-05 | 1.11187e-05 | 1(Win) | true |
| Jsonifier | 8510.47 | 0.050274 | 6156.63ms | 466906 | 1280 | 885625 | 52321 | 0.0309633 | 0.588928 | 3.02461 | 0.397367 | 0.000997205 | 3.45191e-06 | 2.23211e-06 | 2(Loss) | true |
| simdjson (ondemand) | 7132.4 | 0.025833 | 7136.55ms | 466906 | 2560 | 665853 | 62430.1 | 0.0165552 | 0.706688 | 3.55937 | 0.363876 | 0.00086449 | 6.37926e-06 | 4.97541e-06 | 3(Loss) | true |
| simdjson (reflection) | 6887.52 | 0.0379929 | 7358.4ms | 466906 | 4890 | 2.95017e+06 | 64649.7 | 0.314032 | 0.728429 | 3.5497 | 0.366868 | 0.000986542 | 1.17105e-05 | 9.90903e-06 | 4(Loss) | true |
| Glaze | 3253.79 | 0.0765571 | 7452.66ms | 466906 | 160 | 1.75619e+06 | 136848 | 0.0584429 | 1.55208 | 6.39973 | 1.01732 | 0.00150841 | 1.26364e-05 | 1.02804e-05 | 5(Loss) | true |
