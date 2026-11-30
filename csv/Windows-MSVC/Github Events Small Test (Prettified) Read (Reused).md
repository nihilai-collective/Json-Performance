
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1441.54 | 0.123943 | 170.403ms | 2158 | 640 | 2003.89 | 1427.66 | 0.186404 | 1.67713 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 1372.02 | 0 | 190.509ms | 2158 | 30 | 0 | 1500 | 0 | 1.76064 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1366.93 | 0.342259 | 189.279ms | 2158 | 4890 | 129846 | 1505.58 | 0.222837 | 1.7759 | 2(Tie) | true |
| simdjson (ondemand) | 921.85 | 0.249128 | 261.043ms | 2158 | 80 | 2474.68 | 2232.5 | 0.337079 | 2.64307 | 4(Loss) | true |
