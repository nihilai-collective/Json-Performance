
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3145.83 | 0.10954 | 5797.04ms | 631514 | 320 | 1.40731e+07 | 191446 | 0.0962029 | 1(Win) | true |
| Jsonifier (two-stage) | 2721.88 | 0.0768372 | 6734.39ms | 631514 | 640 | 1.84991e+07 | 221266 | 1.78022 | 2(Loss) | true |
| Glaze | 2449.69 | 0.0877535 | 7189.01ms | 631514 | 320 | 1.48944e+07 | 245851 | 0.835103 | 3(Loss) | true |
| simdjson (reflection) | 1589.93 | 0.994048 | 9660.95ms | 631514 | 80 | 1.13427e+09 | 378797 | 0.502623 | 4(Loss) | true |
| simdjson (ondemand) | 1544.75 | 0.179173 | 5581.72ms | 631514 | 80 | 3.90377e+07 | 389875 | 0.0558439 | 5(Loss) | true |
