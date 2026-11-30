
----
### Random Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1411.25 | 0.0315744 | 1310.98ms | 8150 | 4890 | 14787.1 | 5507.47 | 0.055035 | 3.66028 | 15.6805 | 3.11718 | 0.00574875 | 6.48375e-05 | 4.14518e-05 | 1(Win) | true |
| simdjson (ondemand) | 852.577 | 0.0447822 | 1679.59ms | 8150 | 2560 | 42667.6 | 9116.41 | 0.0892431 | 6.00184 | 28.3872 | 5.03485 | 0.0109602 | 2.89494e-05 | 7.62078e-06 | 2(Loss) | true |
