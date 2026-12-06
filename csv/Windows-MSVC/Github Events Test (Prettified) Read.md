
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1034.97 | 0.459842 | 6036.17ms | 65103 | 320 | 2.43507e+07 | 59989.1 | 0.213644 | 2.39048 | 1(Win) | true |
| Jsonifier (two-stage) | 1016.01 | 0.532279 | 6016.42ms | 65103 | 160 | 1.6928e+07 | 61108.8 | 0.1185 | 2.43534 | 2(Loss) | true |
| Glaze | 985.695 | 0.357765 | 6274.61ms | 65103 | 320 | 1.62504e+07 | 62988.1 | 0.53469 | 2.50989 | 3(Loss) | true |
| simdjson (ondemand) | 741.469 | 0.121887 | 8410.34ms | 65103 | 4890 | 5.09376e+07 | 83735.2 | 0.412399 | 3.33755 | 4(Loss) | true |
