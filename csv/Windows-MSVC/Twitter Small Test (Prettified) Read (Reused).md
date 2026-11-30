
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 2151.97 | 0.116486 | 188.768ms | 3808 | 4890 | 18896.3 | 1687.57 | 0.73849 | 1.39659 | 1(Win) | true |
| Jsonifier | 2140.76 | 0.152408 | 190.309ms | 3808 | 1280 | 8556.27 | 1696.41 | 0.0460745 | 1.40405 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2040.58 | 0.155177 | 195.51ms | 3808 | 2560 | 19524.7 | 1779.69 | 0.371747 | 1.47272 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2033.42 | 0.105258 | 199.931ms | 3808 | 4890 | 17280.6 | 1785.95 | 0.369563 | 1.47896 | 3(Tie) | true |
