
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3335.14 | 0.168501 | 788.366ms | 2158 | 4890 | 5286.74 | 617.074 | 0.0197869 | 1.64263 | 5.70575 | 0.968489 | 0.000465003 | 9.87433e-05 | 4.1222e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2565.46 | 0.120075 | 807.359ms | 2158 | 2560 | 2375.31 | 802.207 | 0.0369723 | 2.10593 | 7.6228 | 1.10751 | 0.000465745 | 8.97822e-05 | 4.01848e-05 | 2(Loss) | true |
| simdjson (reflection) | 2553.7 | 0.11267 | 810.907ms | 2158 | 640 | 527.664 | 805.9 | 0.262987 | 2.11883 | 7.26274 | 1.09778 | 0.000926784 | 0.000156395 | 7.96455e-05 | 3(Loss) | true |
| Glaze | 2390 | 0.173688 | 809.202ms | 2158 | 80 | 178.952 | 861.1 | 0.557615 | 2.25716 | 8.49861 | 1.59546 | 0.000463392 | 4.63392e-05 | 3.47544e-05 | 4(Loss) | true |
| simdjson (ondemand) | 2277.71 | 0.287485 | 820.785ms | 2158 | 40 | 269.895 | 903.55 | 0.0497788 | 2.32375 | 7.46339 | 1.06905 | 0.00108897 | 2.31696e-05 | 0 | 5(Loss) | true |
