
----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2128.88 | 0.203072 | 794.959ms | 1213 | 2560 | 3117.16 | 543.387 | 0.0510138 | 2.56055 | 12.1674 | 1.42787 | 0.00150389 | 9.21012e-05 | 8.0508e-06 | 1(Win) | true |
| Glaze | 964.677 | 0.106171 | 868.728ms | 1213 | 4890 | 7926.41 | 1199.17 | 0.247946 | 5.44139 | 21.9143 | 2.9695 | 0.00366362 | 0.000488235 | 0.00028323 | 2(Loss) | true |
