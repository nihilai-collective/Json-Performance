
----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13980.7 | 0.169471 | 738.427ms | 2866 | 30 | 3.2931 | 195.5 | 0.205023 | 0.442568 | 0.967551 | 0.144452 | 0.000348918 | 0 | 0 | 1(Win) | true |
| Glaze | 4445.86 | 0.504947 | 780.202ms | 2866 | 320 | 3083.77 | 614.781 | 0.174145 | 1.24327 | 3.3709 | 0.529658 | 0.00136732 | 2.50785e-05 | 1.09037e-06 | 2(Loss) | true |
| simdjson (reflection) | 514.348 | 0.0658542 | 1257.9ms | 2866 | 4890 | 59884.5 | 5313.97 | 0.128594 | 10.0839 | 35.8728 | 7.51588 | 0.0090265 | 0.00020771 | 0.000111739 | 3(Loss) | true |
