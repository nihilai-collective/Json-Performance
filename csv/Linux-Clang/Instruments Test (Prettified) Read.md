
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3455.63 | 0.539266 | 5023.91ms | 183677 | 160 | 1.19559e+07 | 50690.6 | 0.031463 | 0.716058 | 1(Win) | true |
| Jsonifier (two-stage) | 3387.86 | 0.0801185 | 5169.51ms | 183677 | 4890 | 8.39139e+06 | 51704.6 | 0.790099 | 0.73038 | 2(Loss) | true |
| Glaze | 2076.79 | 0.280975 | 8572.64ms | 183677 | 160 | 8.98632e+06 | 84345.7 | 0.0702292 | 1.19171 | 3(Loss) | true |
| simdjson (ondemand) | 993.894 | 0.336481 | 8996.83ms | 183677 | 160 | 5.62691e+07 | 176244 | 0.0503745 | 2.49059 | 4(Loss) | true |
