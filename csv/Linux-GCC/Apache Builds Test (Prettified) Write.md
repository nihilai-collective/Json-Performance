
----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27750.4 | 0.0849739 | 477.966ms | 136037 | 30 | 473.444 | 4675.07 | 0.20004 | 0.0887001 | 1(Win) | true |
| Glaze | 5921.13 | 0.46603 | 2208.29ms | 136076 | 80 | 834588 | 21916.8 | 0.00975375 | 0.41762 | 2(Loss) | true |
| simdjson (reflection) | 616.127 | 0.261718 | 5461.33ms | 136037 | 30 | 9.11092e+06 | 210565 | 0.0613804 | 4.01739 | 3(Loss) | true |
