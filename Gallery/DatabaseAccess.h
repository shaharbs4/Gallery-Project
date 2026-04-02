#pragma once
#include "IDataAccess.h"
extern "C" {
#include "sqlite3.h"
}
#include <string>
#include <iostream>
#include <vector>

class DatabaseAccess : public IDataAccess
{
public:
    DatabaseAccess(const std::string& dbFile);
    virtual ~DatabaseAccess();

    // album related
    const std::list<Album> getAlbums() override;
    const std::list<Album> getAlbumsOfUser(const User& user) override;
    void createAlbum(const Album& album) override;
    void deleteAlbum(const std::string& albumName, int userId) override;
    bool doesAlbumExists(const std::string& albumName, int userId) override;
    Album openAlbum(const std::string& albumName) override;
    void closeAlbum(Album& pAlbum) override;
    void printAlbums() override;

    // picture related
    void addPictureToAlbumByName(const std::string& albumName, const Picture& picture) override;
    void removePictureFromAlbumByName(const std::string& albumName, const std::string& pictureName) override;
    void tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;
    void untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;
	Picture getPictureByName(const std::string& albumName, const std::string& pictureName) override;//for open picture command

    // user related
    void printUsers() override;
    User getUser(int userId) override;
    void createUser(User& user) override;
    void deleteUser(const User& user) override;
    bool doesUserExists(int userId) override;

    // user statistics
    int countAlbumsOwnedOfUser(const User& user) override;
    int countAlbumsTaggedOfUser(const User& user) override;
    int countTagsOfUser(const User& user) override;
    float averageTagsPerAlbumOfUser(const User& user) override;

    // queries
    User getTopTaggedUser() override;
    Picture getTopTaggedPicture() override;
    std::list<Picture> getTaggedPicturesOfUser(const User& user) override;

    bool open() override;
    void close() override;
    void clear() override;

private:
    sqlite3* m_db;
    std::string m_dbFile;
};