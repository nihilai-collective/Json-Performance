
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3548.85 | 0.0891505 | 814.831ms | 3370 | 1280 | 834.338 | 905.612 | 0.0578521 | 1.50042 | 6.09674 | 1.05134 | 0.000594167 | 3.06009e-05 | 1.08958e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2730.17 | 0.183609 | 843.799ms | 3370 | 40 | 186.866 | 1177.17 | 0.0474074 | 1.95218 | 7.96677 | 1.18546 | 0.00126855 | 2.22552e-05 | 0 | 2(Loss) | true |
| Glaze | 2598.1 | 0.0582903 | 850.822ms | 3370 | 320 | 166.376 | 1237.01 | 0.324409 | 2.04681 | 9.15015 | 1.69021 | 0.00106732 | 1.29822e-05 | 9.273e-07 | 3(Loss) | true |
| simdjson (ondemand) | 2491.06 | 0.052853 | 858.779ms | 3370 | 4890 | 2273.73 | 1290.16 | 0.300278 | 2.12136 | 7.34866 | 1.27507 | 0.00135534 | 7.00272e-05 | 3.31325e-05 | 4(Loss) | true |
| simdjson (reflection) | 2424.02 | 0.189679 | 864.089ms | 3370 | 640 | 4047.7 | 1325.85 | 0.0379618 | 2.18737 | 7.28131 | 1.09911 | 0.00150686 | 4.68286e-05 | 1.34458e-05 | 5(Loss) | true |
