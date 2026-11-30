
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 7579.04 | 0.098992 | 51.3238ms | 3808 | 160 | 35.9986 | 479.163 | 0.192673 | 0.308032 | 1(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 7562.07 | 0.127635 | 50.3741ms | 3808 | 80 | 30.0568 | 480.238 | 0.142954 | 0.308686 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 7536.96 | 0.149669 | 51.2448ms | 3808 | 80 | 41.6062 | 481.837 | 0.492726 | 0.309687 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 7527.59 | 0.0624596 | 51.0316ms | 3808 | 320 | 29.0556 | 482.438 | 0.0970685 | 0.309943 | 3(Tie) | true |
| Glaze | 3642.45 | 0.0509589 | 102.567ms | 3808 | 160 | 41.3015 | 997.019 | 0.0757936 | 0.661455 | 5(Loss) | true |
