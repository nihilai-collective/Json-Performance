
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7876.14 | 0.139703 | 49.2748ms | 3808 | 80 | 33.1948 | 461.087 | 0.0298119 | 0.296626 | 1(Win) | true |
| simdjson (ondemand) | 7756.91 | 0.130732 | 49.7648ms | 3808 | 80 | 29.969 | 468.175 | 0.0587042 | 0.301244 | 2(Loss) | true |
| simdjson (reflection) | 7695.04 | 0.0442244 | 49.7225ms | 3808 | 640 | 27.8789 | 471.939 | 0.01953 | 0.303646 | 3(Loss) | true |
| Jsonifier (two-stage) | 7584.88 | 0.0840935 | 50.4094ms | 3808 | 160 | 25.9383 | 478.794 | 0.116313 | 0.307895 | 4(Loss) | true |
| Glaze | 3842.24 | 0.0371682 | 98.1482ms | 3808 | 320 | 39.4928 | 945.175 | 0.168904 | 0.627405 | 5(Loss) | true |
