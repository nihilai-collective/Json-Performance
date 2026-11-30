
----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14774.1 | 0.300383 | 766.765ms | 7376 | 4890 | 10002.2 | 476.122 | 0.405088 | 0.375964 | 1.1353 | 0.177874 | 0.00013588 | 4.90731e-05 | 2.2679e-05 | 1(Win) | true |
| Glaze | 3217.68 | 0.0941984 | 948.021ms | 7376 | 4890 | 20737.2 | 2186.14 | 0.153825 | 1.62725 | 4.10521 | 0.683433 | 0.000136989 | 7.09203e-05 | 2.54237e-05 | 2(Loss) | true |
| simdjson (reflection) | 479.515 | 0.0817904 | 2209.24ms | 7376 | 4890 | 703966 | 14669.6 | 0.177137 | 10.6649 | 39.3842 | 8.02278 | 0.017165 | 0.000207798 | 0.0001226 | 3(Loss) | true |
