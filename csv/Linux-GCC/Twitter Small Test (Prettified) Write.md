
----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14552.2 | 0.446411 | 30.6233ms | 4300 | 30 | 47.4759 | 281.8 | 0.353607 | 0.153783 | 1(Win) | true |
| Glaze | 3782.57 | 0.045721 | 110.852ms | 4300 | 640 | 157.244 | 1084.13 | 0.347856 | 0.638158 | 2(Loss) | true |
| simdjson (reflection) | 612.098 | 0.125371 | 680.161ms | 4300 | 40 | 2821.94 | 6699.57 | 0.14594 | 4.02802 | 3(Loss) | true |
