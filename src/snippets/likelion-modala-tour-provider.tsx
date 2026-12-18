interface TourContextType {
    cachedData: (key: string, data?: TourDataType[]) => TourDataType[];
    isDataValid: (key: string) => boolean;
}
export const TourContext = createContext<TourContextType>({
    cachedData: () => [],
    isDataValid: () => false
});
export default function Tour({ children }: { children: React.ReactNode }) {
    const { cachedData, isDataValid } = cacheManager();

    return (
        <TourContext.Provider value={{ cachedData, isDataValid }}>
            {children}
        </TourContext.Provider>
    )

}