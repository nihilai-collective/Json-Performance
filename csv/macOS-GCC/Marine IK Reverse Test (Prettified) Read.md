
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1874.38 | 0.330432 | 5763.14ms | 7351818 | 40 | 6.11083e+09 | 3.74057e+06 | 0.824123 | 1(Win) | true |
| Jsonifier | 1829.58 | 0.36893 | 5844.38ms | 7351818 | 40 | 7.9953e+09 | 3.83216e+06 | 0.794768 | 2(Loss) | true |
| simdjson (reflection) | 1767.4 | 0.479119 | 5844.99ms | 7351818 | 40 | 1.44499e+10 | 3.96697e+06 | 0.622779 | 3(Loss) | true |
| simdjson (ondemand) | 1468.91 | 0.560262 | 7547.88ms | 7351818 | 40 | 2.86051e+10 | 4.7731e+06 | 0.934822 | 4(Loss) | true |
| Glaze | 1391.27 | 0.56803 | 7370.39ms | 7351818 | 30 | 2.45826e+10 | 5.03944e+06 | 0.546181 | 5(Loss) | true |
