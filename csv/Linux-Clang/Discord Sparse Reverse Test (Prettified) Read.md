
----
### Discord Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2459.98 | 0.0220675 | 3990.83ms | 83958 | 4890 | 252276 | 32548.4 | 0.0623002 | 2.05486 | 9.39886 | 1.72729 | 0.00443564 | 1.57592e-05 | 9.13642e-06 | 1(Win) | true |
| simdjson (ondemand) | 1920.13 | 0.0410904 | 4903.25ms | 83958 | 2560 | 751594 | 41699.5 | 0.0175411 | 2.63454 | 11.9905 | 1.93493 | 0.0070425 | 1.89315e-05 | 1.13152e-05 | 2(Loss) | true |
