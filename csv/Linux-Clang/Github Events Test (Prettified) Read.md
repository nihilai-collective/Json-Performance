
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1520.28 | 0.0254201 | 4821.19ms | 65103 | 4890 | 527012 | 40839.3 | 0.00100228 | 3.34668 | 11.4373 | 2.20416 | 0.0113962 | 3.67484e-05 | 1.68586e-05 | 1(Win) | true |
| simdjson (ondemand) | 1223.1 | 0.0652094 | 5822.37ms | 65103 | 640 | 701261 | 50762.1 | 0.297611 | 4.18795 | 15.5774 | 2.85118 | 0.0158805 | 4.10887e-05 | 1.12802e-05 | 2(Loss) | true |
