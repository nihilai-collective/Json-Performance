
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10303.2 | 0.0898727 | 6017.34ms | 631514 | 2560 | 7.06513e+06 | 58453.8 | 0.587661 | 0.240139 | 1(Win) | true |
| Jsonifier (two-stage) | 9974.11 | 0.786659 | 6220.99ms | 631514 | 30 | 6.76881e+06 | 60382.2 | 0.565768 | 0.248056 | 2(Loss) | true |
| simdjson (reflection) | 9061.33 | 0.513241 | 6794.89ms | 631514 | 40 | 4.65462e+06 | 66464.7 | 0.0354324 | 0.273052 | 3(Loss) | true |
| simdjson (ondemand) | 8548.87 | 0.0843492 | 6904.86ms | 631514 | 2560 | 9.03963e+06 | 70448.9 | 0.0714868 | 0.289455 | 4(Loss) | true |
| Glaze | 3721.2 | 0.125331 | 8382.11ms | 631514 | 320 | 1.31664e+07 | 161845 | 0.0765824 | 0.665171 | 5(Loss) | true |
