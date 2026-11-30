
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1631.81 | 0.47972 | 4254.52ms | 65103 | 80 | 2.6652e+06 | 38048 | 0.45211 | 1(Win) | true |
| Jsonifier (two-stage) | 1567.13 | 0.227551 | 4066.78ms | 65103 | 640 | 5.20154e+06 | 39618.4 | 0.19828 | 2(Loss) | true |
| simdjson (reflection) | 1354.26 | 0.488358 | 4734.58ms | 65103 | 320 | 1.60406e+07 | 45845.6 | 0.232623 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1307.43 | 0.67575 | 4833.99ms | 65103 | 160 | 1.64763e+07 | 47488 | 1.23474 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 1299.81 | 1.81709 | 4210.22ms | 65103 | 320 | 2.41071e+08 | 47766.4 | 1.26339 | 4(Tie) | true |
